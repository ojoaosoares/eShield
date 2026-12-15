#!/usr/bin/env python3
"""Generate include/eshield_dt.h from ml/dt_rules.json."""
import json

with open("ml/dt_rules.json") as f:
    root = json.load(f)


def emit(node, indent=1):
    pad = "    " * indent
    if "leaf" in node:
        return f"{pad}return {node['leaf']};\n"
    idx = node["feature_idx"]
    thr = node["threshold"]
    out = f"{pad}if (f[{idx}] <= {thr:.4f}f) {{\n"
    out += emit(node["left"], indent + 1)
    out += f"{pad}}} else {{\n"
    out += emit(node["right"], indent + 1)
    out += f"{pad}}}\n"
    return out


code = (
    "/* Auto-generated from ml/dt_rules.json (BCCC QUIC 2025 DecisionTree). */\n"
    "#ifndef ESHIELD_DT_H\n"
    "#define ESHIELD_DT_H\n\n"
    "#define ESHIELD_DT_NFEAT 21\n\n"
    "static inline int eshield_dt_predict(const float f[ESHIELD_DT_NFEAT])\n"
    "{\n"
    + emit(root, 1)
    + "}\n\n"
    "#endif /* ESHIELD_DT_H */\n"
)

with open("include/eshield_dt.h", "w") as f:
    f.write(code)
print("Generated include/eshield_dt.h")
