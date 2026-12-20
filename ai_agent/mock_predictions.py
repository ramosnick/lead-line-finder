"""
Author: Nathan Stevens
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
    """Add a fake lead_prob column to a cleaned table."""
    rng = np.random.default_rng(seed)
    df = df.copy()
    probs = []
    for mat in df["all_mat"]:
        if mat in _KNOWN_PROB:
            probs.append(_KNOWN_PROB[mat])
        else:
            probs.append(round(rng.random(), 3))
    df["lead_prob"] = probs
    return df