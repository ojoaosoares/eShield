#!/usr/bin/env python3
"""Generate integer-only XDP-compatible include/eshield_dt.h from ml/dt_rules.json.
All feature values passed to eshield_dt_predict_xdp() are scaled by 1000 (__s64).
"""
import json

with open("ml/dt_rules.json") as f:
    root = json.load(f)


def emit(node, indent=1):
    pad = "    " * indent
    if "leaf" in node:
        return f"{pad}return {node['leaf']};\n"
    idx = node["feature_idx"]
    thr_scaled = int(round(node["threshold"] * 1000.0))
    out = f"{pad}if (f[{idx}] <= {thr_scaled}LL) {{\n"
    out += emit(node["left"], indent + 1)
    out += f"{pad}}} else {{\n"
    out += emit(node["right"], indent + 1)
    out += f"{pad}}}\n"
    return out


code = (
    "/* Auto-generated integer DecisionTree for XDP (features scaled by 1000). */\n"
    "#ifndef ESHIELD_DT_H\n"
    "#define ESHIELD_DT_H\n\n"
    "#define ESHIELD_DT_NFEAT 21\n\n"
    "static __always_inline int eshield_dt_predict_xdp(const __s64 f[ESHIELD_DT_NFEAT])\n"
    "{\n"
    + emit(root, 1)
    + "}\n\n"
    "#endif /* ESHIELD_DT_H */\n"
)

with open("include/eshield_dt.h", "w") as f:
    f.write(code)
print("Generated integer XDP include/eshield_dt.h")
