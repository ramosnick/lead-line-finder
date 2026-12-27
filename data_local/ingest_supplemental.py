from pathlib import Path
import pandas as pd
import geopandas as gpd

from fetch_census_and_tiger import fetch_census_housing_age, fetch_tiger_block_groups

TARGET_JURISDICTIONS = [
    {"name": "dc", "state": "11", "county": "001"},
    {"name": "washtenaw_ann_arbor", "state": "26", "county": "161"},
    {"name": "muskegon", "state": "26", "county": "121"},
    {"name": "denver", "state": "08", "county": "031"},
    {"name": "arapahoe_englewood", "state": "08", "county": "005"},
]

def main():
    data_local_dir = Path("supplemental_data")
    data_local_dir.mkdir(parents=True, exist_ok=True)

    acs_dfs = []
    tiger_gdfs = []

    for loc in TARGET_JURISDICTIONS:
        print(f'Fetching Census ACS & TIGER for {loc['name']} (State: {loc['state']}, County: {loc['county']})...')

        # Fetch ACS B25034 Housing Age Table
        df_acs = fetch_census_housing_age(state_fips=loc['state'], county_fips=loc['county'])
        acs_dfs.append(df_acs)

        # Fetch TIGER Block Group Polygons (EPSG:4326)
        gdf_tiger = fetch_tiger_block_groups(state=loc['state'], county=loc['county'])
        tiger_gdfs.append(gdf_tiger)


    # Combine and save raw supplemental tables in data_local/supplemental_data
    master_acs = pd.concat(acs_dfs, ignore_index=True)
    master_acs.to_csv(data_local_dir / "census_acs_b25034_raw.csv", index=False)
    print(f'Saved master ACS table ({len(master_acs):,} rows) to data_local/census_acs_b25034_raw.csv')

    # Combine GeoDataFrames and export to GeoJSON via .to_file()
    master_tiger = pd.concat(tiger_gdfs, ignore_index=True)
    master_tiger.to_file(data_local_dir / "tiger_block_groups_raw.geojson", driver="GeoJSON")
    print(f'Saved master TIGER boundaries ({len(master_tiger):,} polygons) to data_local/tiger_block_groups_raw.geojson')

if __name__ == "__main__":
    main()



