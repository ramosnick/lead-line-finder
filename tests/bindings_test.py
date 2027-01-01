"""
Author: Nicholas Ramos
"""

"""
README:
This is an extension of lynxhack_spatial_test, it verifies that PYBIND11 is
properly hooked up to the cpp_engine and all SOAs and parcel/service
structs can be created and manipulated in Python, if you have trouble 
getting python to find lynxhack_spatial module be sure to build with --config Release:

`cmake --build build --config Release`
"""
import sys
import gc
import numpy as np
from pathlib import Path

BUILD_DIR = Path(__file__).resolve().parent.parent / "build" / "Release"
sys.path.insert(0, str(BUILD_DIR))

import lynxhack_spatial as llf

services = llf.ServiceLineSOA()
parcels = llf.ParcelRecordSOA()


### SERVICE LINES ###
services.push_back(llf.service_line_record(
    record_id=1, pwsid="MI0000220", street_addr="100 North Main Street",
    zip_code=48104, lat=42.280000, lon=-83.740000,
    all_mat=llf.PipeMaterial.UNKNOWN,
))

services.push_back(llf.service_line_record(
    record_id=2, pwsid="MI0000220", street_addr="102 North Main StreEt",
    zip_code=48104, lat=42.280200, lon=-83.740000,
    util_mat=llf.PipeMaterial.LEAD, all_mat=llf.PipeMaterial.LEAD,
    verif_source=llf.VerificationSource.VERIFIED_BY_DIG,
))

services.push_back(llf.service_line_record(
    record_id=3, pwsid="MI0000220", street_addr="104 North Main Street",
    zip_code=48104, lat=42.280700, lon=-83.740000,
    util_mat=llf.PipeMaterial.NON_LEAD, all_mat=llf.PipeMaterial.NON_LEAD,
    verif_source=llf.VerificationSource.RECORD_BASED,
))

services.push_back(llf.service_line_record(
    record_id=4, pwsid="MI0000220", street_addr="106 North Main STreet",
    zip_code=48104, lat=42.281500, lon=-83.740000,
    util_mat=llf.PipeMaterial.LEAD, all_mat=llf.PipeMaterial.LEAD,
    verif_source=llf.VerificationSource.VERIFIED_BY_DIG,
))

### PARCEL RECORDS ###

parcels.push_back(llf.parcel_record(
    record_id=101, street_addr="100 N Main ST",
    zip_code=48104, lat=42.280000, lon=-83.740000,
    year_built=1925
))

parcels.push_back(llf.parcel_record(
    record_id=102, street_addr="102 N MAIN ST",
    zip_code=48104, lat=42.280200, lon=-83.740000,
    year_built=1932
))

llf.zip_sort(services, parcels)
feats = llf.populate_spatial_features(services, parcels)

idx = int(np.where(feats.record_id == 1)[0][0])

assert feats.matched_year_built[idx] == 1925
assert feats.known_neighbors_50[idx] == 1
assert feats.known_neighbors_100[idx] == 2
assert feats.known_neighbors_250[idx] == 3
assert feats.confirmed_lead_250[idx] == 2
assert np.isclose(feats.lead_ratio_50[idx], 1.0)
assert np.isclose(feats.lead_ratio_100[idx], 0.5)
assert np.isclose(feats.lead_ratio_250[idx], 2.0/3.0)
assert np.isclose(feats.nearest_lead_dist[idx], 22.108, atol=0.1)

#Zero copy check, read-only check, lifetime checks

arr = feats.lead_ratio_50

assert np.shares_memory(arr, feats.lead_ratio_50)
assert arr.flags.writeable is False
del feats
gc.collect()
assert np.isclose(arr[idx], 1.0)

print("ALL TESTS PASSED")