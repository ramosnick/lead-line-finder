import pytest
from ai_agent.schema_mapper import map_headers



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