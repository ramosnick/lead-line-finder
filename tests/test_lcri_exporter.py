"""
Author: Nathan Stevens
"""

import pandas as pd
from ai_agent.lcri_exporter import build_lcri_export
from ai_agent.material_normalizer import PipeMaterial


def _sample_table() -> pd.DataFrame:
    return pd.DataFrame({"street_addr": ["920 Forest Lane", "1400 Nathan Street"], 
                         "util_mat": [PipeMaterial.LEAD, PipeMaterial.UNKNOWN],
                         "cust_mat": [PipeMaterial.GRR, PipeMaterial.NON_LEAD],
                         "all_mat": [PipeMaterial.UNKNOWN, PipeMaterial.UNKNOWN],
                         "lead_prob": [0.0, 1.0],
                         "dig_rank": [2.0, 1.0],
                         "zip_code": [80204, 80222],})


def test_labels():
    out = build_lcri_export(_sample_table())
    assert out["CALCULATED Service Line Material"][0] == "Lead Status Unknown"


def test_headers():
    out = build_lcri_export(_sample_table())
    assert list(out.columns) == ["Site Address","System-Owned Material", 
                                 "Customer-Owned Material", "CALCULATED Service Line Material",
                                 "Model Lead Probability", "Model Dig Rank"]


def test_dropped_columns():
    out = build_lcri_export(_sample_table())
    assert "zip_code" not in out.columns


def test_model_columns():
    out = build_lcri_export(_sample_table())
    assert out["Model Lead Probability"][1] == 1.0