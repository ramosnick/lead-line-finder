"""
Author: Michael Seymour
"""

import requests
import geopandas as gpd
import pandas as pd
import pygris


def fetch_census_housing_age(
        state_fips: str,
        county_fips: str,
        year: int = 2024,
        api_key: str | None = None
) -> pd.DataFrame:
    state_fips = str(state_fips).zfill(2)
    county_fips = str(county_fips).zfill(3)
    
    url = f"https://api.census.gov/data/{year}/acs/acs5"
    params = {
        "get": "group(B25034)",
        "for": "block group:*",
        "in": f"state:{state_fips} county:{county_fips}"
    }

    if api_key:
        params["key"] = api_key

    resp = requests.get(url, params=params, timeout=60)
    resp.raise_for_status()
    data = resp.json()

    headers = data[0]
    df = pd.DataFrame(data[1:], columns=headers)

    df['geoid'] = (
        df['state'].str.zfill(2) 
        + df['county'].str.zfill(3) 
        + df['tract'].str.zfill(6) 
        + df['block group'].str.zfill(1)
    )
    df['tract_geoid'] = df['geoid'].str[:11]

    est_cols = [c for c in df.columns if c.startswith("B25034_") and c.endswith("E")]
    for col in est_cols:
        df[col] = pd.to_numeric(df[col], errors="coerce")


    return df

def fetch_tiger_block_groups (
        state: str,
        county: str,
        year: int = 2024
) -> gpd.GeoDataFrame:
    bg_gdf = pygris.block_groups(state=state, county=county, year=year)
    bg_gdf = bg_gdf[['GEOID', 'geometry']].to_crs("EPSG:4326").copy()
    bg_gdf['GEOID'] = bg_gdf['GEOID'].astype(str).str.zfill(12)
    return bg_gdf






