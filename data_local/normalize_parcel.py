"""
Author: Michael Seymour
"""

import zlib
import pandas as pd
import numpy as np
from pathlib import Path


def deterministic_hash64(val: str) -> np.uint64:
    """
    Generates a process independent, deterministic 64 bit uint hash
    matching contracts.hpp record_id primary keys
    """
    return np.uint64(zlib.crc32(str(val).encode('utf-8')))


def standardize_parcel_df(
        raw_df: pd.DataFrame,
        col_mapping: dict,
) -> pd.DataFrame:

    """
    Standardizes raw assessor parcel attributes to match contracts.hpp struct parcel_record.
    """
    out_df = pd.DataFrame()

    # 64 bit uint numeric hash of APN/Parcel ID or street address
    out_df['record_id'] = raw_df[col_mapping['parcel_id']].apply(deterministic_hash64)
    out_df['street_addr'] = raw_df[col_mapping['street_addr']].astype(str).str.strip().str.upper()
    out_df['zip_code'] = raw_df.get(col_mapping.get('zip_code'), 0).fillna(0).astype(np.uint32)
    out_df['lat'] = raw_df[col_mapping['lat']].astype(float)
    out_df['lon'] = raw_df[col_mapping['lon']].astype(float)
    out_df['year_built'] = pd.to_numeric(raw_df[col_mapping['year_built']], errors='coerce').fillna(0).astype(np.uint16)

    return out_df

def main():
    base_dir = Path(__file__).parent
    output_dir = base_dir / "supplemental_data"
    output_dir.mkdir(parents=True, exist_ok=True)

    output_file = output_dir / "parcels_standardized.csv"

    # Define raw parcel csv file locations and their column mappings
    parcel_configs = [
        { 
            "file": base_dir / "raw_data" / "dc_parcels_raw.csv", 
            "mapping": {"parcel_id": "SSL", "street_addr": "PREMISESADDRESS", "zip_code": "ZIP_CODE", "lat": "LATITUDE", "lon": "LONGITUDE", "year_built": "AYB"} 
             
        }, 
        { 
            "file": base_dir / "raw_data" / "denver_parcels_raw.csv", 
            "mapping": {"parcel_id": "SCHEDULE_NUMBER", "street_addr": "ADDRESS_LINE1", "zip_code": "ZIP_CODE", "lat": "LATITUDE", "lon": "LONGITUDE", "year_built": "YEAR_BUILT"} 
        }, 
        { 
            "file": base_dir / "raw_data" / "englewood_parcels_raw.csv", 
            "mapping": {"parcel_id": "accountid", "street_addr": "address", "zip_code": "zip", "lat": "lat", "lon": "lon", "year_built": "yearstructbuilt"} 
        }, 
        { 
            "file": base_dir / "raw_data" / "ann_arbor_parcels_raw.csv", 
            "mapping": {"parcel_id": "ASRIDPARCELID", "street_addr": "SITEADDRESS", "zip_code": "SITEZIP", "lat": "lat", "lon": "lon", "year_built": "YEAR_BUILT"} 
        }, 
        { 
            "file": base_dir / "raw_data" / "muskegon_parcels_raw.csv", 
            "mapping": {"parcel_id": "PARCEL_NUM", "street_addr": "PROP_ADDRESS", "zip_code": "Zip", "lat": "lat", "lon": "lon", "year_built": "YEAR_BUILT"} 
        } 
    ]

    standardized_dfs = []
    for cfg in parcel_configs:
        if cfg['file'].exists():
            print(f'Loading and standardizing {cfg['file'].name}...')
            raw_df = pd.read_csv(cfg['file'])
            std_df = standardize_parcel_df(raw_df, cfg['mapping'])
            standardized_dfs.append(std_df)
        else:
            print(f'Warning: Raw parcel file not found at {cfg['file']}')

    if standardized_dfs:
        master_parcels = pd.concat(standardized_dfs, ignore_index=True)
        master_parcels.to_csv(output_file, index=False)
        print(f'Successfully saved {len(master_parcels):,} standardized parcel records to {output_file}!')
    else:
        print("No raw parcel files processed. Please check file paths in raw_data/.")


if __name__ == "__main__":
    main()