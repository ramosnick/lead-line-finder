import pandas as pd

den_df = pd.read_csv("raw_data/denver_water_lsl_raw.csv", low_memory=False)
engl_df = pd.read_csv("raw_data/englewood_water_lsl_raw.csv", low_memory=False)
dc_df = pd.read_csv("raw_data/dc_water_lsl_raw.csv", low_memory=False)
ann_df = pd.read_csv("raw_data/ann_arbor_water_lsl_raw.csv", low_memory=False)
musk_df = pd.read_csv("raw_data/muskegon_water_lsl_raw.csv", low_memory=False)

den_df.sample(n=min(200, len(den_df)), random_state=42).to_csv("sample_data/den_sample_200.csv", index=False)
engl_df.sample(n=min(200, len(engl_df)), random_state=42).to_csv("sample_data/engl_sample_200.csv", index=False)
dc_df.sample(n=min(200, len(dc_df)), random_state=42).to_csv("sample_data/dc_sample_200.csv", index=False)
ann_df.sample(n=min(200, len(ann_df)), random_state=42).to_csv("sample_data/ann_sample_200.csv", index=False)
musk_df.sample(n=min(200, len(musk_df)), random_state=42).to_csv("sample_data/musk_sample_200.csv", index=False)

print("Samples successfully generated")