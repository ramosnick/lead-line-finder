"""
Authon: Nathan Stevens
Streamlit page: upload a service line CSV, clean it, then show the result.
Run with: streamlit run app.py
"""


import pandas as pd
import streamlit as st
import pydeck as pdk

from ai_agent.schema_mapper import prepare_table
from ai_agent.mock_predictions import make_mock_predictions
from ai_agent.lcri_exporter import build_lcri_export
from ai_agent.map_colors import add_map_colors


st.title("Lead Line Finder")
st.write("Upload a service line inventory CSV to clean and classify it.")

uploaded = st.file_uploader("Service line CSV", type="csv")
if uploaded is not None:

    df = prepare_table(pd.read_csv(uploaded))
    df = make_mock_predictions(df)
    export = build_lcri_export(df)
    df = add_map_colors(df)

    # Show material names (LEAD) instead of enum objects (PipeMaterial.LEAD)
    for col in ["util_mat", "cust_mat", "all_mat"]:
        df[col] = df[col].map(lambda m: m.name)

    table_tab, dig_tab, map_tab, export_tab = st.tabs(["Table", "Dig list", "Map", "LCRI export"])

    with table_tab:

        st.subheader("Summary")
        counts = df["all_mat"].value_counts()
        cols = st.columns(len(counts))
        for box, (material, n) in zip(cols, counts.items()):
            box.metric(material, n)

        st.subheader(f"Cleaned table ({len(df)} rows)")
        st.dataframe(df)

        st.download_button("Download cleaned CSV", df.to_csv(index=False),
                        file_name="cleaned_inventory.csv")


    with dig_tab:
        dig_list = df[df["dig_rank"].notna()].sort_values("dig_rank")
        st.dataframe(dig_list[["dig_rank", "street_addr", "zip_code", "lead_prob"]], hide_index=True)


    with export_tab:
        st.dataframe(export, hide_index=True)
        st.download_button("Download lcri export CSV", export.to_csv(index=False), 
                           file_name="lcri_export.csv")
        st.caption("Model columns are predictions, not verified classifications")


    with map_tab:
        map_df = df.dropna(subset=["lat","lon"])
        map_df = df[["lon", "lat", "color", "street_addr", "all_mat", "lead_prob"]]

        layer = pdk.Layer("ScatterplotLayer", data=map_df, get_position="[lon, lat]",
                  get_fill_color="color", get_radius=150, pickable=True)
        view_state = pdk.ViewState(latitude=map_df["lat"].mean(), longitude=map_df["lon"].mean(),
                      zoom = 10)
        deck = pdk.Deck(layers=[layer], initial_view_state=view_state, 
                       tooltip={"text": "{street_addr}\n{all_mat}\n{lead_prob}"})

        st.pydeck_chart(deck)