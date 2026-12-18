import pytest 

from ai_agent.material_normalizer import PipeMaterial, normalize_material


@pytest.mark.parametrize(
    "raw, expected",
    [
        ("lead", PipeMaterial.LEAD),
        ("LEAD", PipeMaterial.LEAD),
        ("Pb", PipeMaterial.LEAD),
        ("Galvanized", PipeMaterial.GRR),
        ("galv", PipeMaterial.GRR),
        (" Copper ", PipeMaterial.NON_LEAD),
        ("Ductile   Iron", PipeMaterial.NON_LEAD),
        ("PVC", PipeMaterial.NON_LEAD),
        ("NonLead", PipeMaterial.NON_LEAD),
        ("Confirmed lead service line; included in the Lead Reduction Program.", PipeMaterial.LEAD),
        ("No lead service line. Not included in Lead Reduction Program.", PipeMaterial.NON_LEAD),
    ],
)

def test_known_spellings(raw, expected):
    assert normalize_material(raw) == expected


@pytest.mark.parametrize("raw", [None, "", "  "])
def test_blank_is_unknown(raw):
    assert normalize_material(raw) == PipeMaterial.UNKNOWN


def test_non_lead_is_not_lead():
    assert normalize_material("non-lead") == PipeMaterial.NON_LEAD


def test_guess_is_not_confirmed_lead():
    assert normalize_material("unknown - likely lead") == PipeMaterial.UNKNOWN


def test_values_match_cpp_contract():
    assert PipeMaterial.NON_LEAD.value == 1
    assert PipeMaterial.LEAD.value == 2
    assert PipeMaterial.GRR.value == 3
    assert PipeMaterial.UNKNOWN.value == 4