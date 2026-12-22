"""
Author: Nathan Stevens

Purpose: Assign colors to the materials on the map
"""

import pandas as pd
from ai_agent.material_normalizer import PipeMaterial


_MATERIAL_COLORS = {
    PipeMaterial.LEAD: [255, 0, 0],
    PipeMaterial.GRR: [255, 165, 0],
    PipeMaterial.NON_LEAD: [0, 255, 0]
}


def add_map_colors(df: pd.DataFrame) -> pd.DataFrame:
    """Set each map to a determined color in _MATERIAL_COLORS, 
    and calculate unknown colors"""

    df = df.copy()
    colors = []

    for mat, prob in zip(df["all_mat"], df["lead_prob"]):
        if mat in _MATERIAL_COLORS:
            colors.append(_MATERIAL_COLORS[mat])
        else:
            colors.append([int(255*prob), 0, 255])

    df["color"] = colors

    return df
