#!/usr/bin/env python3
"""Train Decision Tree, Random Forest, and MLP detectors on BCCC QUIC 2025."""

import json
import os
import time
import joblib
import numpy as np
import pandas as pd
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import (
    accuracy_score,
    f1_score,
    precision_score,
    recall_score,
    roc_auc_score,
)
from sklearn.model_selection import train_test_split
from sklearn.neural_network import MLPClassifier
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.tree import DecisionTreeClassifier

CSV_PATH = os.path.expanduser(
    "~/Downloads/bccc-udp-quic-ddos-2025/CSVs/quic_multiclass.csv"
)

XDP_FEATURES = [
    "initial_dcid_len",
    "initial_scid_len",
    "PacketsCount",
    "FwdPacketsCount",
    "BwdPacketsCount",
    "TotalPayloadBytes",
    "BytesRate",
    "PacketsRate",
    "n_initial",
    "n_handshake",
    "n_0rtt",
    "n_short",
    "n_long",
    "InitialBytesShare",
    "ShortBytesShare",
    "LongBytesShare",
    "SegmentSizeMean",
    "SegmentSizeMax",
    "SegmentSizeMin",
    "HeaderBytesMean",
    "ServerPortIs443",
]


def eval_model(name, clf, X_test, y_test):
    t0 = time.perf_counter()
    y_pred = clf.predict(X_test)
    dt_ms = (time.perf_counter() - t0) * 1000.0
    y_prob = clf.predict_proba(X_test)[:, 1]
    print(
        f"[{name:<14}] acc={accuracy_score(y_test, y_pred):.4f} "
        f"prec={precision_score(y_test, y_pred):.4f} "
        f"rec={recall_score(y_test, y_pred):.4f} "
        f"f1={f1_score(y_test, y_pred):.4f} "
        f"auc={roc_auc_score(y_test, y_prob):.4f} "
        f"infer_ms={dt_ms:.1f}"
    )


def export_dt_json(dt, features, out_path):
    tree = dt.tree_

    def node_dict(nid):
        if tree.feature[nid] < 0:
            counts = tree.value[nid][0]
            return {"leaf": int(np.argmax(counts)), "probs": counts.tolist()}
        return {
            "feature": features[tree.feature[nid]],
            "feature_idx": int(tree.feature[nid]),
            "threshold": float(tree.threshold[nid]),
            "left": node_dict(int(tree.children_left[nid])),
            "right": node_dict(int(tree.children_right[nid])),
        }

    with open(out_path, "w") as f:
        json.dump(node_dict(0), f, indent=2)


def main():
    os.makedirs("ml/models", exist_ok=True)
    use_cols = XDP_FEATURES + ["label"]
    df = pd.read_csv(CSV_PATH, usecols=use_cols, low_memory=False)
    df = df[df["label"].isin(["benign", "attack"])].copy()

    y = (df["label"] == "attack").astype(np.int32).to_numpy()
    X = df[XDP_FEATURES].replace([np.inf, -np.inf], np.nan).fillna(0.0).to_numpy(dtype=np.float32)

    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.2, stratify=y, random_state=42
    )
    print(f"Samples: train={len(X_train)} test={len(X_test)} benign={(y==0).sum()} attack={(y==1).sum()}")

    dt = DecisionTreeClassifier(max_depth=6, class_weight="balanced", random_state=42)
    dt.fit(X_train, y_train)
    eval_model("DecisionTree", dt, X_test, y_test)
    joblib.dump(dt, "ml/models/dt_quic.joblib")
    export_dt_json(dt, XDP_FEATURES, "ml/dt_rules.json")

    rf = RandomForestClassifier(
        n_estimators=20, max_depth=8, class_weight="balanced", n_jobs=-1, random_state=42
    )
    rf.fit(X_train, y_train)
    eval_model("RandomForest", rf, X_test, y_test)
    joblib.dump(rf, "ml/models/rf_quic.joblib")

    # Balance training subset for fast MLP convergence
    idx_b = np.where(y_train == 0)[0]
    idx_a = np.where(y_train == 1)[0]
    rng = np.random.default_rng(42)
    idx_a_sub = rng.choice(idx_a, size=min(len(idx_a), len(idx_b) * 3), replace=False)
    idx_bal = np.concatenate([idx_b, idx_a_sub])
    rng.shuffle(idx_bal)

    nn = make_pipeline(
        StandardScaler(),
        MLPClassifier(hidden_layer_sizes=(32, 16), max_iter=30, early_stopping=True, random_state=42),
    )
    nn.fit(X_train[idx_bal], y_train[idx_bal])
    eval_model("MLP_NN", nn, X_test, y_test)
    joblib.dump(nn, "ml/models/nn_quic.joblib")


if __name__ == "__main__":
    main()
