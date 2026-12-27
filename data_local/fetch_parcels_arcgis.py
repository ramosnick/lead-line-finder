"""
Author: Michael Seymour
"""

import time
import requests
import pandas as pd
from pathlib import Path


ARCGIS_PARCEL_SOURCES = {
    "dc_parcels": {
        "url": "https://maps2.dcgis.dc.gov/dcgis/rest/services/DCGIS_DATA/Property_and_Land_WebMercator/FeatureServer/25",
        "out_fields": "SSL,PREMISESADDRESS,ZIP_CODE,LATITUDE,LONGITUDE,AYB",
        "page_limit": 1000,
    },
    "denver_parcels": {
        "url": "https://services1.arcgis.com/zdB7qR0BtYrg0Xpl/arcgis/rest/services/ODC_PROP_PARCELS_A/FeatureServer/245",
        "out_fields": "SCHEDULER_NUMBER,ADDRESS_LINE1,ZIP_CODE,LATITUDE,LONGITUDE,YEAR_BUILT",
        "page_limit": 1000,
    },
    "ann_arbor_parcels": {
        "url": "",
        "out_fields": "ASRIDPARCELID,SITEADDRESS,SITEZIP,lat,lon,YEAR_BUILT",
        "page_limit": 1000,
    },
    "englewood_parcels": {
        "url": "",
        "out_fields": "accountid,address,zip,lat,lon,yearstructbuilt",
        "page_limit": 1000,
    },
    "muskegon": {
        "url": "https://gis.muskegoncountygis.com/arcgis/rest/services/Layers/Parcels_PivotPoint/FeatureServer",
        "out_fields": "PARCEL_NUM,PROP_ADDRESS,Zip,lat,lon,YEAR_BUILT",
        "page_limit": 1000,
    }
}

def fetch_arcgis_parcel_table(
        service_url: str,
        out_fields: str,
        page_limit: int = 1000,
        max_total_records: int = 5000
) -> pd.DataFrame:

    offset = 0
    all_records = []
    headers = {"User-Agent": "LeadLineFinder/1.0 (Student Team ML Ingestion)"}

    while len(all_records) < max_total_records:
        params = {
            "where": "1=1",
            "out_fields": out_fields,
            "outSR": "4326",
            "f": "json",
            "resultOffset": offset,
            "resultRecordCount": min(page_limit, max_total_records - len(all_records))
        }

        resp = requests.get(service_url, params=params, headers=headers, timeout=30)
        if not resp.ok:
            print(f'Query failed at offset {offset} with status {resp.status_code}')
            break

        data = resp.json()
        features = data.get("features", [])
        if not features:
            break

        for feat in features:
            attrs = feat.get("attributes", {})
            geom = feat.get("geometry", {})

            if "LATITUDE" not in attrs or pd.isna(attrs.get("LATITUDE")):
                if 'y' in geom and 'x' in geom:
                    attrs["LATITUDE"] = geom['y']
                    attrs["LONGITUDE"] = geom['x']

            all_records.append(attrs)

        print(f'   Fetched {len(all_records):,} records (offset {offset})...')
        offset += len(features)

        if not data.get("exceededTransferLimit", False):
            break

        # Defensive delay to prevent rate-limiting
        time.sleep(0.2)

    return pd.DataFrame(all_records)

def main():
    raw_dir = Path(__file__).parent / "raw_data"
    raw_dir.mkdir(parents=True, exist_ok=True)

    for source_name, cfg in ARCGIS_PARCEL_SOURCES.items():
        print(f'\n--- Querying {source_name} ---')
        df_parcels = fetch_arcgis_parcel_table(
            service_url=cfg["url"],
            out_fields=cfg["out_fields"],
            page_limit=cfg["page_limit"],
            max_total_records=5000
        )

        if not df_parcels.empty:
            out_path = raw_dir / f"{source_name}_raw.csv"
            df_parcels.to_csv(out_path, index=False)
            print(f"Saved {len(df_parcels):,} records to {out_path}")
        else:
            print(f"No records fetched for {source_name}.")

if __name__ == "__main__":
    main()