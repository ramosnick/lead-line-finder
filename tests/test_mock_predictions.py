import pandas as pd
from ai_agent.material_normalizer import PipeMaterial
from ai_agent.mock_predictions import make_mock_predictions


def _sample_table() -> pd.DataFrame:
    return pd.DataFrame({"all_mat": [PipeMaterial.LEAD, PipeMaterial.NON_LEAD, PipeMaterial.GRR,
                                      PipeMaterial.UNKNOWN, PipeMaterial.UNKNOWN, PipeMaterial.UNKNOWN]})


def test_known_materials():
    out = make_mock_predictions(_sample_table())
    assert out.loc[0, "lead_prob"] == 1.0   # LEAD
    assert out.loc[1, "lead_prob"] == 0.0   # NON_LEAD
    assert out.loc[2, "lead_prob"] == 1.0   # GRR


def test_unknown_materials_probs():
    out = make_mock_predictions(_sample_table())
    for row in range(3, len(out["lead_prob"])):
        assert 0 <= out.loc[row, "lead_prob"] <= 1


def test_unknown_materials_ranks():
    out = make_mock_predictions(_sample_table())
    for row in range(3):
        assert pd.isna(out.loc[row, "dig_rank"])
    for row in range(3, 6):
        assert not pd.isna(out.loc[row, "dig_rank"])


def test_rank_1_highest():
    out = make_mock_predictions(_sample_table())
    top = out[out["dig_rank"] == 1]
    assert top["lead_prob"].iloc[0] == out.loc[[3, 4, 5], "lead_prob"].max()


def test_same_seed():
    out1 = make_mock_predictions(_sample_table())
    out2 = make_mock_predictions(_sample_table())
    assert out1.equals(out2)


def test_input_unchanged():
    original = _sample_table()
    make_mock_predictions(original)
    assert "lead_prob" not in original.columns
