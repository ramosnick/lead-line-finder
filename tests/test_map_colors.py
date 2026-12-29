"""
Author: Nathan Stevens
"""

import pytest 
import pandas as pd
from ai_agent.map_colors import add_map_colors
from ai_agent.material_normalizer import PipeMaterial


def _sample_table() -> pd.DataFrame:
    return pd.DataFrame({"all_mat": [PipeMaterial.UNKNOWN, PipeMaterial.LEAD, PipeMaterial.UNKNOWN],
                         "lead_prob": [0.1, 1.0, 0.9],})


def test_lead_color():
    out = add_map_colors(_sample_table())
    assert out["color"][1] == [255, 0, 0]


def test_unknown():
    out = add_map_colors(_sample_table())
    assert out["color"][0] < out["color"][2]