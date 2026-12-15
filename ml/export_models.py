#!/usr/bin/env python3
"""Export DT, RF (5 trees), and quantized integer MLP NN to include/eshield_ml_models.h."""
import json
import joblib
import numpy as np


def emit_tree(node, indent=1):
    pad = "    " * indent
    if "leaf" in node:
        return f"{pad}return {node['leaf']};\n"
    idx = node["feature_idx"]
    thr_scaled = int(round(node["threshold"] * 1000.0))
    out = f"{pad}if (f[{idx}] <= {thr_scaled}LL) {{\n"
    out += emit_tree(node["left"], indent + 1)
    out += f"{pad}}} else {{\n"
    out += emit_tree(node["right"], indent + 1)
    out += f"{pad}}}\n"
    return out


def sklearn_tree_to_c(tree, fname):
    t = tree.tree_

    def walk(nid, indent=1):
        pad = "    " * indent
        if t.feature[nid] < 0:
            return f"{pad}return {int(np.argmax(t.value[nid][0]))};\n"
        idx = int(t.feature[nid])
        thr = int(round(float(t.threshold[nid]) * 1000.0))
        s = f"{pad}if (f[{idx}] <= {thr}LL) {{\n"
        s += walk(int(t.children_left[nid]), indent + 1)
        s += f"{pad}}} else {{\n"
        s += walk(int(t.children_right[nid]), indent + 1)
        s += f"{pad}}}\n"
        return s

    return f"static __always_inline int {fname}(const __s64 f[ESHIELD_DT_NFEAT])\n{{\n{walk(0)}}}\n\n"


def main():
    with open("ml/dt_rules.json") as f:
        dt_root = json.load(f)

    rf = joblib.load("ml/models/rf_quic.joblib")
    nn_pipe = joblib.load("ml/models/nn_quic.joblib")
    scaler = nn_pipe.named_steps["standardscaler"]
    mlp = nn_pipe.named_steps["mlpclassifier"]

    lines = [
        "/* Auto-generated integer ML models (DT, RF, MLP) for XDP tail calls. */",
        "#ifndef ESHIELD_ML_MODELS_H",
        "#define ESHIELD_ML_MODELS_H",
        "",
        "#define ESHIELD_DT_NFEAT 21",
        "",
        "struct eshield_nn_scratch {",
        "    __s64 f[21];",
        "    __s64 x[21];",
        "    __s64 h1[32];",
        "    __s64 h2[16];",
        "};",
        "",
        f"static __always_inline int eshield_dt_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])\n{{\n{emit_tree(dt_root)}}}\n",
    ]

    # Export 5 trees from RF for fast in-XDP majority vote
    n_rf = min(5, len(rf.estimators_))
    for i in range(n_rf):
        lines.append(sklearn_tree_to_c(rf.estimators_[i], f"eshield_rf_tree_{i}"))

    lines.append("static __always_inline int eshield_rf_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])\n{")
    lines.append("    int votes = 0;")
    for i in range(n_rf):
        lines.append(f"    votes += eshield_rf_tree_{i}(f);")
    lines.append(f"    return (votes >= {(n_rf // 2) + 1}) ? 1 : 0;")
    lines.append("}\n")

    # Export quantized MLP (21 -> 32 -> 16 -> 1) using fixed-point Q10 (scale 1024)
    # Note: f[i] is already scaled by 1000, so (f[i] - mean*1000) / std fits in int64.
    mean_x1000 = [int(round(m * 1000.0)) for m in scaler.mean_]
    inv_std_q10 = [int(round(1024.0 / (s * 1000.0))) for s in scaler.scale_]

    w0, w1, w2 = mlp.coefs_
    b0, b1, b2 = mlp.intercepts_

    def fmt_arr(name, vals):
        body = ", ".join(f"{int(v)}LL" for v in vals)
        return f"static const __s64 {name}[] = {{ {body} }};"

    lines.append(fmt_arr("nn_mean_x1000", mean_x1000))
    lines.append(fmt_arr("nn_inv_std_q10", inv_std_q10))
    lines.append(fmt_arr("nn_w0_q10", [round(x * 1024.0) for x in w0.flatten()]))
    lines.append(fmt_arr("nn_b0_q20", [round(x * 1048576.0) for x in b0]))
    lines.append(fmt_arr("nn_w1_q10", [round(x * 1024.0) for x in w1.flatten()]))
    lines.append(fmt_arr("nn_b1_q20", [round(x * 1048576.0) for x in b1]))
    lines.append(fmt_arr("nn_w2_q10", [round(x * 1024.0) for x in w2.flatten()]))
    lines.append(f"static const __s64 nn_b2_q20 = {int(round(float(b2[0]) * 1048576.0))}LL;\n")

    lines.append(
        """static __always_inline int eshield_nn_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT],
                                                 struct eshield_nn_scratch *sc)
{
    for (int i = 0; i < 21; i++)
        sc->x[i] = ((f[i] - nn_mean_x1000[i]) * nn_inv_std_q10[i]);

    for (int j = 0; j < 32; j++) {
        __s64 acc = nn_b0_q20[j];
        for (int i = 0; i < 21; i++)
            acc += (sc->x[i] * nn_w0_q10[i * 32 + j]) >> 10;
        sc->h1[j] = acc > 0 ? (acc >> 10) : 0;
    }

    for (int k = 0; k < 16; k++) {
        __s64 acc = nn_b1_q20[k];
        for (int j = 0; j < 32; j++)
            acc += sc->h1[j] * nn_w1_q10[j * 16 + k];
        sc->h2[k] = acc > 0 ? (acc >> 10) : 0;
    }

    __s64 out = nn_b2_q20;
    for (int k = 0; k < 16; k++)
        out += sc->h2[k] * nn_w2_q10[k];
    return out > 0 ? 1 : 0;
}

#endif /* ESHIELD_ML_MODELS_H */
"""
    )

    with open("include/eshield_ml_models.h", "w") as f:
        f.write("\n".join(lines))
    print("Generated include/eshield_ml_models.h (DT + RF + MLP)")


if __name__ == "__main__":
    main()
