"""
README: To run this file, run this command from the project root:
python -m pytest tests/
More info on using the C++ structs in Python below...
"""
import sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
for sub in ("build/Release", "build/Debug", "build"):
    candidate = root / sub
    if candidate.is_dir():
        sys.path.insert(0, str(candidate))

import lynxhack_spatial
import pytest

"""
Using PyBind11 structs and classes:

Constructing Structs:
Every init has default values set so if you need to instantiate an empty struct you can do so.
That being said some member variables are set to readonly for code safety
if you need something to be mutable please let me know and I can change it, or if you'd like to change
it yourself you can do so in bindings.cpp. Change the .def_readonly() lines to
.def_readwrite() lines.

The initializers also support kwargs.

Example:
rec = lynxhack_spatial.service_line_record(
    record_id=101
    pwsid="CA1910067"
    street_addr="123 ABC Street"
    util_mat=ls.PipeMaterial.LEAD
    )

^^ A service_line_record struct with record_id, pwsid, street_addr, and util_mat
all set to specified values with everything else left as default.

--Updating fields:
rec.street_addr="456 CPP Street"

"""

@pytest.mark.parametrize("attr, value", [
    ("street_hash", 111),
    ("offset", 222),
    ("length", 333,)
])

def test_street_addr_ref_is_read_only(attr, value):
    feat = lynxhack_spatial.street_addr_ref()
    with pytest.raises(AttributeError):
        setattr(feat, attr, value)

@pytest.mark.parametrize("attr, value", [
    ("record_id", 101),
    ("matched_year_built", 2003),
    ("address_match_score", 0.2),
    ("known_neighbors_50", 1),
    ("known_neighbors_100", 2),
    ("known_neighbors_250", 3),
    ("lead_ratio_50", 0.5),
    ("lead_ratio_100", 0.4),
    ("lead_ratio_250", 0.2),
    ("nearest_lead_dist", 0.67),
    ("confirmed_lead_250", 8008),
])
def test_spatial_feature_is_readonly(attr, value):
    feat = lynxhack_spatial.spatial_features()
    with pytest.raises(AttributeError):
        setattr(feat, attr, value)

def test_service_line_record_is_read_write():
    feat = lynxhack_spatial.service_line_record()

    feat.record_id = 101
    feat.pwsid = "CA12345"
    feat.street_addr = "123 ILY Way"
    feat.zip_code = 12345
    feat.lat = 12.123
    feat.lon = 12.123
    feat.year_built = 2003
    feat.util_mat = lynxhack_spatial.PipeMaterial.LEAD
    feat.cust_mat = lynxhack_spatial.PipeMaterial.GRR
    feat.all_mat = lynxhack_spatial.PipeMaterial.LEAD
    feat.verif_source = lynxhack_spatial.VerificationSource.UNVERIFIED

    assert feat.record_id == 101
    assert feat.pwsid == "CA12345"
    assert feat.street_addr == "123 ILY Way"
    assert feat.zip_code == 12345
    assert feat.lat == 12.123
    assert feat.lon == 12.123
    assert feat.year_built == 2003
    assert feat.util_mat == lynxhack_spatial.PipeMaterial.LEAD
    assert feat.cust_mat == lynxhack_spatial.PipeMaterial.GRR
    assert feat.all_mat == lynxhack_spatial.PipeMaterial.LEAD
    assert feat.verif_source == lynxhack_spatial.VerificationSource.UNVERIFIED

def test_parcel_record_is_read_write():
    feat = lynxhack_spatial.parcel_record()

    feat.record_id = 101
    feat.street_addr = "456 UR Cute Loop"
    feat.zip_code = 12345
    feat.lat = 12.123
    feat.lon = 12.123
    feat.year_built = 8008

    assert feat.record_id == 101
    assert feat.street_addr == "456 UR Cute Loop"
    assert feat.zip_code == 12345
    assert feat.lat == 12.123
    assert feat.lon == 12.123
    assert feat.year_built == 8008

def test_field_dig_event_is_read_write():
    feat = lynxhack_spatial.field_dig_event()

    feat.dig_date = 11212026
    feat.record_id = 101
    feat.street_addr = "456 pickup stix"
    feat.lat = 12.123
    feat.lon = 12.123
    feat.util_mat = lynxhack_spatial.PipeMaterial.LEAD
    feat.cust_mat = lynxhack_spatial.PipeMaterial.LEAD

    assert feat.dig_date == 11212026
    assert feat.record_id == 101
    assert feat.street_addr == "456 pickup stix"
    assert feat.lat == 12.123
    assert feat.lon == 12.123
    assert feat.util_mat == lynxhack_spatial.PipeMaterial.LEAD
    assert feat.cust_mat == lynxhack_spatial.PipeMaterial.LEAD

@pytest.mark.parametrize("attr, value", [
    ("record_id", 123),
    ("street_addr", "123 Mocha St"),
    ("lat", 12.123),
    ("lon", 12.123),
])

def test_prediction_record_is_hybrid(attr, value):
    feat = lynxhack_spatial.prediction_record()

    feat.lead_prob = 0.20
    feat.dig_score = 0.999

    with pytest.raises(AttributeError):
        setattr(feat, attr, value)

    assert feat.lead_prob == pytest.approx(0.20)
    assert feat.dig_score == 0.999
    