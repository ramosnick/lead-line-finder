"""
Author: Nathan Stevens
This is just the fake model output for the UI
"""

import numpy as np
import pandas as pd
from ai_agent.material_normalizer import PipeMaterial


_KNOWN_PROB = {
    PipeMaterial.LEAD: 1.0,
    PipeMaterial.NON_LEAD: 0.0,
    PipeMaterial.GRR: 1.0,
}


def make_mock_predictions(df: pd.DataFrame, seed: int = 42) -> pd.DataFrame:
    """Add a fake lead_prob column to a cleaned table. dig_rank then 
    makes another column and ranks the probability of lead"""
    rng = np.random.default_rng(seed)
    df = df.copy()
    probs = []
    for mat in df["all_mat"]:
        if mat in _KNOWN_PROB:
            probs.append(_KNOWN_PROB[mat])
        else:
            probs.append(round(rng.random(), 3))
    df["lead_prob"] = probs
    unknown = df["all_mat"] == PipeMaterial.UNKNOWN
    dig_rank = df.loc[unknown, "lead_prob"].rank(ascending=False, method="first")
    df["dig_rank"] = dig_rank.astype("Int64")
    return df