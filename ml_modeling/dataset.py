"""
Author: Michael Seymour
"""

import numpy as np
import pandas as pd

# Mapping aligned with PipeMaterial in contracts.hpp (1=NON_LEAD, 2=LEAD, 3=GRR, 4=UNKNOWN)
LEAD_CODES = {2, 3}
NON_LEAD_CODES = {1}
UNKNOWN_CODES = {4}

def derive_lcri_target(df: pd.DataFrame) -> pd.Series:
    """
    Constructs the EPA LCRI compliant binary target label:
      - Returns 1 (positive) if util_mat or cust_mat is in {2, 3} (LEAD or GRR)
      - Returns 0 (negative) if both util_mat and cust_mat are in {1} (NON_LEAD)
      - Returns -1 (masked/unknown) if either side is UNKNOWN (4) and neither is LEAD/GRR
    """

    # Guard
    if "util_mat" not in df.columns or "cust_mat" not in df.columns:
        raise KeyError("Input DataFrame must contain 'util_mat' and 'cust_mat' columns.")

    util = df['util_mat']
    cust = df['cust_mat']

    # Condition 1: Positive (1)
    is_lead_cond = util.isin([2, 3]) | cust.isin([2, 3])

    # Condition 2: Negative (0)
    is_non_lead_cond = (util == 1) & (cust == 1)

    # Apply vectorized selection
    conditions = [is_lead_cond, is_non_lead_cond]
    choices = [1, 0]

    return pd.Series(
        np.select(conditions, choices, default=-1),
        index=df.index,
        name="is_lead"
    )


def resolve_property_age_prior (df: pd.DataFrame) -> pd.Series:
    """
    Constructs the two tier property age prior:
      - Uses `matched_year_built` if matched_year_built > 0 and address_match_score >= 0.70
      - Falls back to `acs_median_year_built` otherwise
    """

    return np.where(
        (df["matched_year_built"] > 0) & (df["address_match_score"] >= 0.70),
        df["matched_year_built"],
        df["acs_median_year_built"]
    )




def build_feature_matrix (
        df: pd.DataFrame,
        spatial_features_df: pd.DataFrame | None=None
) -> tuple[pd.DataFrame, pd.Series, pd.Series]:

    """
    Assembles the complete training matrix X, target vector y, and unknown_mask

    Feature columns included in X:
      - year_built_prior
      - acs_median_year_built
      - address_match_score
      - lead_ratio_50, lead_ratio_100, lead_ratio_250
      - nearest_lead_dist
      - confirmed_lead_250
      - zip_code

    Returns:
      - X (pd.DataFrame): clean feature matrix
      - y (pd.Series): Binary target vector (0 or 1 for known lines)
      - unknown_mask (pd.Series): Boolean mask indicating UNKNOWN lines for inference
    """

    spatial_cols = ["matched_year_built", "address_match_score",
                            "lead_ratio_50", "lead_ratio_100", "lead_ratio_250",
                            "nearest_lead_dist", "confirmed_lead_250"]

    if spatial_features_df is None:
        X = df.copy()
        X[spatial_cols] = 0
    else:
        X = pd.merge(df, spatial_features_df, on="record_id", how="left")
        X[spatial_cols] = X[spatial_cols].fillna(0)

    lcri_target = derive_lcri_target(X)
    resolved_property_age = resolve_property_age_prior(X)

    X["year_built_prior"] = resolved_property_age
    X = X[["year_built_prior", "acs_median_year_built", "address_match_score",
            "lead_ratio_50", "lead_ratio_100", "lead_ratio_250",
            "nearest_lead_dist", "confirmed_lead_250", "zip_code"]]

    unknown_mask = (lcri_target == -1)
    y = lcri_target

    return (X, y, unknown_mask)



