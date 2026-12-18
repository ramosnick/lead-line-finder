"""
Author: Michael Seymour
"""

import requests
import pandas as pd
import geopandas as gpd
from pathlib import Path

def fetch_arcgis_to_csv (
    layer_url : str, 
    output_csv_path: str, 
    where_clause: str = "1=1", 
    out_fields: str = "*" 
) -> pd.DataFrame:

    clean_url = layer_url.rstrip("/").removesuffix("/query")
    
    meta_resp = requests.get(f"{clean_url}?f=json").json()
    max_records = meta_resp.get("maxRecordCount", 1000)

    offset = 0
    all_features = []

    while True:
        params = {
            "where": where_clause,
            "outFields": out_fields,
            "outSR": "4326",
            "f": "geojson",
            "resultOffset": offset,
            "resultRecordCount": max_records
        }

        response = requests.get(f"{clean_url}/query", params=params)
        response.raise_for_status()
        data = response.json()

        features = data.get("features", [])
        if not features:
            break

        all_features.extend(features)

        if len(features) < max_records:
            break

        offset += len(features)

    gdf = gpd.GeoDataFrame.from_features(all_features, crs="EPSG:4326")
    gdf['lon'] = gdf.geometry.x
    gdf['lat'] = gdf.geometry.y
    df = pd.DataFrame(gdf.drop(columns=['geometry']))

    output_path = Path(output_csv_path)
    output_path.parent.mkdir(parents=True, exist_ok=True)
    df.to_csv(output_path, index=False)
    print(f"Successfully saved {len(df):,} records to {output_csv_path}")

    return df

if __name__ == "__main__":

    DENVER_URL = "https://services.arcgis.com/czCXlxn6hYtK4vdg/arcgis/rest/services/LRP_Inventory_LCRR_DEMO/FeatureServer/0"
    ENGLEWOOD_URL = "https://services6.arcgis.com/2gwTlp6STLlfLYIT/arcgis/rest/services/ServiceLine_viewing_500c95811257450fb8180497872d86cf/FeatureServer/0"
    DC_URL = "https://geo.dcwater.com/arcgis/rest/services/Public/WaterServiceInfo_new/MapServer/0"
    ANN_ARBOR_URL = "https://a2mapscw.a2gov.org/a2arcgis/rest/services/Cityworks/CWSWaterServiceLeadMaterial/MapServer/0"
    MUSKEGON_URL = "https://maps.muskegoncountygis.com/arcgis/rest/services/City_of_Muskegon/City_of_Muskegon_Water_Service_Material/FeatureServer/0"

    fetch_arcgis_to_csv(DENVER_URL, "raw_data/denver_water_lsl_raw.csv")
    fetch_arcgis_to_csv(ENGLEWOOD_URL, "raw_data/englewood_water_lsl_raw.csv")
    fetch_arcgis_to_csv(DC_URL, "raw_data/dc_water_lsl_raw.csv")
    fetch_arcgis_to_csv(ANN_ARBOR_URL, "raw_data/ann_arbor_water_lsl_raw.csv")
    fetch_arcgis_to_csv(MUSKEGON_URL, "raw_data/muskegon_water_lsl_raw.csv")

