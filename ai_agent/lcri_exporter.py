"""
Author: Nathan Stevens

Purpose: Every utility must send its state a service line inventory by 
        Nov 1, 2027. This file changes our table into the forms columns
"""


import pandas as pd
from ai_agent.material_normalizer import PipeMaterial


_CDPHE_LABELS = {
    PipeMaterial.LEAD: "Lead",
    PipeMaterial.GRR: "Galvanized Requiring Replacement",
    PipeMaterial.UNKNOWN: "Lead Status Unknown",
    PipeMaterial.NON_LEAD: "Non-Lead",
}

_EXPORT_COLUMNS = {
    "street_addr": "Site Address",
    "util_mat": "System-Owned Material",
    "cust_mat": "Customer-Owned Material",
    "all_mat": "CALCULATED Service Line Material",
    "lead_prob": "Model Lead Probability",
    "dig_rank": "Model Dig Rank",
}


def build_lcri_export(df: pd.DataFrame) -> pd.DataFrame:
    """Turn the table into the lcri export"""
    df = df.copy()

    mats = ["util_mat", "cust_mat", "all_mat"]

    for col in mats:
        df[col] = df[col].map(_CDPHE_LABELS)

    df = df[[c for c in _EXPORT_COLUMNS if c in df.columns]]
    df = df.rename(columns=_EXPORT_COLUMNS)

    return df
    


