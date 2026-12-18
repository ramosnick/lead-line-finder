"""
Authon: Nathan Stevens
Streamlit page: upload a service line CSV, clean it, then show the result.
Run with: streamlit run app.py
"""


import pandas as pd
import streamlit as st

from ai_agent.schema_mapper import prepare_table


st.title("Lead Line Finder")
st.write("Upload a service line inventory CSV to clean and classify it.")

uploaded = st.file_uploader("Service line CSV", type="csv")

if uploaded is not None:
    df = prepare_table(pd.read_csv(uploaded))

    # Show material names (LEAD) instead of enum objects (PipeMaterial.LEAD)
    for col in ["util_mat", "cust_mat", "all_mat"]:
        df[col] = df[col].map(lambda m: m.name)

    st.subheader("Summary")
    counts = df["all_mat"].value_counts()
    cols = st.columns(len(counts))
    for box, (material, n) in zip(cols, counts.items()):
        box.metric(material, n)

    st.subheader(f"Cleaned table ({len(df)} rows)")
    st.dataframe(df)

    st.download_button("Download cleaned CSV", df.to_csv(index=False),
                       file_name="cleaned_inventory.csv")