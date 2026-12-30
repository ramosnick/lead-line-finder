#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <unordered_map>
#include <string>
#include "contracts.hpp"

namespace llf {

    struct ServiceLineSOA {

        std::hash<std::string_view> hash_fn;

        std::vector<uint64_t> record_id;
        std::vector<std::string> pwsid;
        std::vector<uint32_t> zip_code;
        std::vector<double> lat;
        std::vector<double> lon;
        std::vector<uint16_t> year_built;
        std::vector<PipeMaterial> util_mat;
        std::vector<PipeMaterial> cust_mat;
        std::vector<PipeMaterial> all_mat;
        std::vector<VerificationSource> verif_source;

        std::vector<street_addr_ref> addr_ref;
        std::vector<char> addr_arena;

        std::unordered_map<uint64_t, uint32_t> id_to_index;

        void push_back(const service_line_record&);

    };

    struct ParcelRecordSOA {

        std::hash<std::string_view> hash_fn;

        std::vector<uint64_t> record_id;
        std::vector<uint32_t> zip_code;
        std::vector<double> lat;
        std::vector<double> lon;
        std::vector<uint16_t> year_built;

        std::vector<street_addr_ref> addr_ref;
        std::vector<char> addr_arena;

        std::unordered_map<uint64_t, uint32_t> id_to_index;

        void push_back(const parcel_record&);

    };

    struct SpatialFeaturesSOA {

        std::vector<uint64_t> record_id;
        std::vector<uint16_t> matched_year_built;
        std::vector<float> address_match_score;

        std::vector<uint16_t> known_neighbors_50;
        std::vector<uint16_t> known_neighbors_100;
        std::vector<uint16_t> known_neighbors_250;

        std::vector<float> lead_ratio_50;
        std::vector<float> lead_ratio_100;
        std::vector<float> lead_ratio_250;
        std::vector<float> nearest_lead_dist;
        std::vector<uint16_t> confirmed_lead_250;

        //This is only here for safety for now, later
        //we will ensure that SpatialFeaturesSOA is synced
        //with ServiceRecordSOA and remove this map
        std::unordered_map<uint64_t, uint32_t> id_to_index;

        void push_back(const spatial_features&);

    };

    void zip_sort(ServiceLineSOA& service_line, ParcelRecordSOA& parcel_record);
    SpatialFeaturesSOA populate_spatial_features(const ServiceLineSOA& service_line, const ParcelRecordSOA& parcel_record);

}