import pytest
import pandas as pd
from ai_agent.material_normalizer import PipeMaterial
from ai_agent.schema_mapper import map_headers, clean_zip, clean_year, prepare_table




def test_denver_headers():
    columns = ["OBJECTID", "prem_full_addr",
           "parcelyearbuilt", "PREM_POSTAL", "x", "y",
           "Category_Desc"]
    expected = {"OBJECTID": "record_id", "prem_full_addr": "street_addr",
            "parcelyearbuilt": "year_built", "PREM_POSTAL": "zip_code",
            "x": "lon", "y": "lat"}
    assert map_headers(columns) == expected


@pytest.mark.parametrize(
        "header",
        [
            " Street Address ", 
             "STREET ADDRESS", 
             "street address"
        ]
)
def test_ignores_case_and_spaces(header):
    assert map_headers([header]) == {header: "street_addr"}


def test_unknown_columns():
    columns = ["Category_Desc", "batch"]
    expected = {}
    assert map_headers(columns) == expected


def test_lon_and_lat():
    columns = ["x", "y"]
    expected = {"x": "lon", "y": "lat"}
    assert map_headers(columns) == expected


@pytest.mark.parametrize(
    "raw, expected",
    [
        (802092127, "80209"),
        ("80209-2127", "80209"),
        ("80209", "80209"),
        (80209.0, "80209"),
        (None, None),
        ("02134", "02134")
    ]
)
def test_clean_zip(raw, expected):
    assert clean_zip(raw) == expected


@pytest.mark.parametrize(
    "raw, expected",
    [
        (1908.0, 1908),
        (1984, 1984),
        (0, None),
        (None, None),
    ]
)
def test_clean_year(raw, expected):
    assert clean_year(raw) == expected


def test_prepare_table():
    raw = pd.DataFrame({
        "OBJECTID": [1, 2],
        "Street Address": ["435 S CLARKSON ST", "4055 E EVANS AVE"],
        "PREM_POSTAL": [802092127, 80222],
        "parcelyearbuilt": [1908.0, 0],
        "util_mat": ["Lead", "Copper"],
        "cust_mat": ["Copper", None],
        "batch": [1, 2],
    })
    out = prepare_table(raw)
    assert "batch" not in out.columns
    assert list(out["zip_code"]) == ["80209", "80222"]
    assert out["year_built"][0] == 1908
    assert pd.isna(out["year_built"][1])
    assert list(out["all_mat"]) == [PipeMaterial.LEAD, PipeMaterial.UNKNOWN]