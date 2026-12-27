"""
Author: Michael Seymour
"""

import numpy as np
import pandas as pd
from sklearn.model_selection import GroupKFold
from sklearn.metrics import brier_score_loss, recall_score, roc_auc_score

def precision_at_k (
        y_true: np.ndarray,
        y_prob: np.ndarray,
        k: int = 50
) -> float:
    """
    Computes Precision@k: Hit rate of true lead lines in top k highest probability digs
    """

    if len(y_true) == 0 or k <= 0:
        return 0.0

    # Rank indices by descending predicted probability
    top_k_indices = np.argsort(y_prob)[::-1][:min(k, len(y_prob))]

    return float(np.mean(y_true[top_k_indices] == 1))

def recall_at_k (
        y_true: np.ndarray,
        y_prob: np.ndarray,
        k: int = 50
) -> float:
    """
    Computes Recall@k: Proportion of total positive lead lines captured in top k digs
    """

    total_positives = np.sum(y_true == 1)
    if total_positives == 0 or k <= 0:
        return 0.0

    top_k_indices = np.argsort(y_prob)[::-1][:min(k, len(y_prob))]
    positives_in_top_k = np.sum(y_true[top_k_indices] == 1)
    return float(positives_in_top_k / total_positives)


def evaluate_spatial_cv (
        df: pd.DataFrame,
        model_cls,
        model_params: dict,
        feature_cols: list[str],
        target_col: str = "is_lead",
        group_col: str = "spatial_block_id",
        n_splits: int = 5,
        top_k_values: list[int] = [8, 9]
) -> dict:
    """
    Executes Spatial Block GroupKFold cross validation holding out entire Census Block Groups/Tracts
    to eliminate street-level spatial leakage
    """

    gkf = GroupKFold(n_splits=n_splits)
    groups = df[group_col]
    X = df[feature_cols]
    y = df[target_col].values

    metrics_history = {
        "brier_score": [],
        "roc_auc": [],
    }

    for k in top_k_values:
        metrics_history[f"precision_at_{k}"] = []
        metrics_history[f"recall_at_{k}"] = []

    print(f"Starting {n_splits}-Fold Spatial Block GroupKFold CV across {df[group_col].nunique()} Census Blocks...")

    for fold, (train_idx, val_idx) in enumerate(gkf.split(X, y, groups=groups)):
        X_train, y_train = X.iloc[train_idx], y[train_idx]
        X_val, y_val = X.iloc[val_idx], y[val_idx]

        # fit model on spatial training blocks
        clf = model_cls(**model_params)
        clf.fit(X_train, y_train)

        # Predict probabilities on held out spatial blocks
        y_prob = clf.predict_proba(X_val)[:, 1]

        # Compute metrics on out of sample block
        brier = brier_score_loss(y_val, y_prob)
        auc = roc_auc_score(y_val, y_prob)

        metrics_history["brier_score"].append(brier)
        metrics_history["roc_auc"].append(auc)

        for k in top_k_values:
            p_k = precision_at_k(y_val, y_prob, k=k)
            r_k = recall_at_k(y_val, y_prob, k=k)
            metrics_history[f"precision_at_k{k}"].append(p_k)
            metrics_history[f"recall_at_k{k}"].append(r_k)

        print(f"    Fold {fold + 1} ({len(val_idx)} rows): Brier={brier:.4f}, AUC={auc:.4f}, P@50={metrics_history['precision_at_50'][-1]:.2%}")

    # Aggregate mean metrics across folds
    summary = {metric: float(np.mean(vals)) for metric, vals in metrics_history.items()}
    return summary