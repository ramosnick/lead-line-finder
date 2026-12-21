import pytest

from ai_agent.rules_engine import combine_materials
from ai_agent.material_normalizer import PipeMaterial

@pytest.mark.parametrize(
    "util_mat, cust_mat, expected",
    [
        (PipeMaterial.LEAD, PipeMaterial.LEAD, PipeMaterial.LEAD),
        (PipeMaterial.GRR, PipeMaterial.UNKNOWN, PipeMaterial.GRR),
        (PipeMaterial.UNKNOWN, PipeMaterial.GRR, PipeMaterial.GRR),
        (PipeMaterial.NON_LEAD, PipeMaterial.UNKNOWN, PipeMaterial.UNKNOWN),
        (PipeMaterial.UNKNOWN, PipeMaterial.NON_LEAD, PipeMaterial.UNKNOWN),
        (PipeMaterial.NON_LEAD, PipeMaterial.NON_LEAD, PipeMaterial.NON_LEAD),
        (PipeMaterial.NON_LEAD, PipeMaterial.LEAD, PipeMaterial.LEAD),
        (PipeMaterial.LEAD, PipeMaterial.UNKNOWN, PipeMaterial.LEAD),
        (PipeMaterial.GRR, PipeMaterial.LEAD, PipeMaterial.LEAD),
    ]
)
def test_combine_materials(util_mat, cust_mat, expected):
    assert combine_materials(util_mat, cust_mat) == expected
