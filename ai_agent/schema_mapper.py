"""
Author: Nathan Stevens
"""


_HEADER_ALIASES: dict[str, str] = {
    # record_id
    "objectid": "record_id",
    "record_id": "record_id",
    "id": "record_id",
    # street_addr
    "prem_full_addr": "street_addr",
    "street_addr": "street_addr",
    "street address": "street_addr",
    "address": "street_addr",
    "service address": "street_addr",
    # zip_code
    "prem_postal": "zip_code",
    "zip_code": "zip_code",
    "zip code": "zip_code",
    "zip": "zip_code",
    "postal code": "zip_code",
    # year_built
    "parcelyearbuilt": "year_built",
    "year_built": "year_built",
    "year built": "year_built",
    "yearbuilt": "year_built",
    # lat
    "y": "lat",
    "lat": "lat",
    "latitude": "lat",
    # lon
    "x": "lon",
    "lon": "lon",
    "long": "lon",
    "longitude": "lon",
}


def map_headers(columns: list[str]) -> dict[str, str]:

    """Match a file's column names to our filed names. Unknown columns are left out."""
    result = {}
    for col in columns: 
        key = " ".join(col.split()).lower()
        if key in _HEADER_ALIASES:
            result[col] = _HEADER_ALIASES[key]
    return result