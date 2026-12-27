"""
Author: Michael Seymour
"""
import os
import requests
import geopandas as gpd
import pandas as pd
import pygris

# Global variable to hold comma separated list of Census variable IDs
B25034_VARS = ",".join([f"B25034_{i:03d}E" for i in range(1, 12)])

def fetch_census_housing_age(
        state_fips: str,
        county_fips: str,
        year: int = 2022,
        api_key: str | None = None,
) -> pd.DataFrame:

    """
    Fetches ACS 5-year table B25034 (Year Structure Built) for all Block Groups in a target county.
    """


    # API key error handling
    if not api_key:
        api_key = os.getenv("CENSUS_API_KEY")

    if not api_key:
        raise ValueError(
            "Census API key is required for 'block_group:*' wildcard queries.\n"
            "Get a free key at https://api.census.gov/data/key_signup.html\n"
            "Then set it in your environment: export CENSUS_API_KEY='your_key_here'"
        )

    
    state_fips = str(state_fips).zfill(2)
    county_fips = str(county_fips).zfill(3)


    # Querying API
    url = f"https://api.census.gov/data/{year}/acs/acs5"
    params = {
        "get": B25034_VARS,
        "for": "block group:*",
        "in": f"state:{state_fips} county:{county_fips}",
        "key": api_key
    }

    headers = {"User-Agent": "LeadLineFinder/1.0 (Student Team ML Pipeline)"}
    resp = requests.get(url, params=params, headers=headers, timeout=60)

    # Response error checking
    if not resp.ok:
        raise RuntimeError(
            f'\nCensus API HTTP {resp.status_code} Erorr for state={state_fips}, county={county_fips}:\n'
            f'Response snippet: {resp.text[:300]}'
        )

    try:
        data = resp.json()
    except Exception as e:
        raise RuntimeError(
            f'Failed to parse JSON from Census API (URL: {resp.url}).\n'
            f'Server returned non-JSON payload:\n{resp.text[:300]}'
        ) from e

    headers_list = data[0]
    df = pd.DataFrame(data[1:], columns=headers_list)

    # Standardize uppercase 12-digit GEOID (State + county + tract + block group)
    df['GEOID'] = (
        df['state'].str.zfill(2) 
        + df['county'].str.zfill(3) 
        + df['tract'].str.zfill(6) 
        + df['block group'].str.zfill(1)
    )
    df['tract_geoid'] = df['GEOID'].str[:11]


    # Cast raw B25034 estimate count strings to float for downstream media interpolation
    est_cols = [c for c in df.columns if c.startswith("B25034_") and c.endswith("E")]
    for col in est_cols:
        df[col] = pd.to_numeric(df[col], errors="coerce")


    return df

def fetch_tiger_block_groups (
        state: str,
        county: str,
        year: int = 2022,
) -> gpd.GeoDataFrame:
    bg_gdf = pygris.block_groups(state=state, county=county, year=year)
    bg_gdf = bg_gdf[['GEOID', 'geometry']].to_crs("EPSG:4326").copy()
    bg_gdf['GEOID'] = bg_gdf['GEOID'].astype(str).str.zfill(12)
    return bg_gdf






