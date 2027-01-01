#include "spatial_store.hpp"
#include "fuzzy_match.hpp"
#include "address_normalizer.hpp"
#include "contracts.hpp"
#include "kd_tree.hpp"
#include <functional>
#include <algorithm>
#include <type_traits>

namespace {
    
    std::vector<uint32_t> sort_column(const std::vector<uint32_t>& zip_code) {

        std::vector<uint32_t> indices(zip_code.size());
        for(size_t i = 0; i < zip_code.size(); ++i) {
            indices[i] = i;
        }

        std::sort(indices.begin(), indices.end(), 
                [&zip_code](uint32_t a, uint32_t b) 
                {return zip_code[a] < zip_code[b];});

        return indices;

    }

    template <typename T>
    void reorder_column(std::vector<T>& col, const std::vector<uint32_t>& sorted) {

        std::vector<T> new_column(col.size());

        for(uint32_t i = 0; i < col.size(); ++i) {
            new_column[i] = col[sorted[i]];
        }

        col = std::move(new_column);


    }

}

void llf::ServiceLineSOA::push_back(const service_line_record& service_line) {
     
    record_id.push_back(service_line.record_id);

    pwsid.push_back(service_line.pwsid);
    zip_code.push_back(service_line.zip_code);
    lat.push_back(service_line.lat);
    lon.push_back(service_line.lon);
    year_built.push_back(service_line.year_built);
    util_mat.push_back(service_line.util_mat);
    cust_mat.push_back(service_line.cust_mat);
    all_mat.push_back(service_line.all_mat);
    verif_source.push_back(service_line.verif_source);

    //FIXME:
    //Using addr_buf below to get normalized copies of street addr into the SOA
    //will likely be a major source of latency due to unneccessary heap allocations
    //If time permits this will be addressed in later weeks.

    std::string addr_buf = service_line.street_addr;
    llf::normalize_address(addr_buf);
    
    addr_ref.push_back(
        street_addr_ref{hash_fn(addr_buf),
            static_cast<uint32_t>(addr_arena.size()),
            static_cast<uint16_t>(addr_buf.size())}
        );
    addr_arena.insert(addr_arena.end(), addr_buf.begin(), addr_buf.end());

}

void llf::ParcelRecordSOA::push_back(const parcel_record& record) {

    id_to_index[record.record_id] = record_id.size();
    record_id.push_back(record.record_id);

    zip_code.push_back(record.zip_code);
    lat.push_back(record.lat);
    lon.push_back(record.lon);
    year_built.push_back(record.year_built);

    std::string addr_buf = record.street_addr;
    llf::normalize_address(addr_buf);

    addr_ref.push_back(
        street_addr_ref{static_cast<uint64_t>(hash_fn(addr_buf)),
            static_cast<uint32_t>(addr_arena.size()),
            static_cast<uint16_t>(addr_buf.size())}
        );
    addr_arena.insert(addr_arena.end(), addr_buf.begin(), addr_buf.end());

}

void llf::SpatialFeaturesSOA::push_back(const spatial_features& features) {

    id_to_index[features.record_id] = record_id.size(); //This is only here for safety for now

    record_id.push_back(features.record_id);
    matched_year_built.push_back(features.matched_year_built);
    address_match_score.push_back(features.address_match_score);
    
    known_neighbors_50.push_back(features.known_neighbors_50);
    known_neighbors_100.push_back(features.known_neighbors_100);
    known_neighbors_250.push_back(features.known_neighbors_250);

    lead_ratio_50.push_back(features.lead_ratio_50);
    lead_ratio_100.push_back(features.lead_ratio_100);
    lead_ratio_250.push_back(features.lead_ratio_250);
    nearest_lead_dist.push_back(features.nearest_lead_dist);
    confirmed_lead_250.push_back(features.confirmed_lead_250);

}

void llf::zip_sort(ServiceLineSOA& service_line, ParcelRecordSOA& parcel_record) {

    std::vector<uint32_t> sorted_i = sort_column(service_line.zip_code);
    
    reorder_column(service_line.record_id, sorted_i);
    reorder_column(service_line.pwsid, sorted_i);
    reorder_column(service_line.zip_code, sorted_i);
    reorder_column(service_line.lat, sorted_i);
    reorder_column(service_line.lon, sorted_i);
    reorder_column(service_line.year_built, sorted_i);
    reorder_column(service_line.util_mat, sorted_i);
    reorder_column(service_line.cust_mat, sorted_i);
    reorder_column(service_line.all_mat, sorted_i);
    reorder_column(service_line.verif_source, sorted_i);
    reorder_column(service_line.addr_ref, sorted_i);

    sorted_i = sort_column(parcel_record.zip_code);

    reorder_column(parcel_record.record_id, sorted_i);
    reorder_column(parcel_record.zip_code, sorted_i);
    reorder_column(parcel_record.lat, sorted_i);
    reorder_column(parcel_record.lon, sorted_i);
    reorder_column(parcel_record.year_built, sorted_i);
    reorder_column(parcel_record.addr_ref, sorted_i);

    //Just mapping record_ids for O(1) lookups
    for(uint32_t i = 0; i < parcel_record.record_id.size(); ++i) {
        parcel_record.id_to_index[parcel_record.record_id[i]] = i;
    }
    for(uint32_t i = 0; i < service_line.record_id.size(); ++i) {
        service_line.id_to_index[service_line.record_id[i]] = i;
    }
}

llf::SpatialFeaturesSOA llf::populate_spatial_features(const ServiceLineSOA& service_line, const ParcelRecordSOA& parcel_record) {

    llf::SpatialFeaturesSOA spatial_features = {};

    //Should never be more of any member than there are record_ids
    spatial_features.matched_year_built.resize(service_line.record_id.size());
    spatial_features.address_match_score.resize(service_line.record_id.size());

    spatial_features.known_neighbors_50.resize(service_line.record_id.size());
    spatial_features.known_neighbors_100.resize(service_line.record_id.size());
    spatial_features.known_neighbors_250.resize(service_line.record_id.size());

    spatial_features.lead_ratio_50.resize(service_line.record_id.size(), -1.0);
    spatial_features.lead_ratio_100.resize(service_line.record_id.size(), -1.0);
    spatial_features.lead_ratio_250.resize(service_line.record_id.size(), -1.0);
    spatial_features.nearest_lead_dist.resize(service_line.record_id.size(), -1.0);
    spatial_features.confirmed_lead_250.resize(service_line.record_id.size());

    //Matching all record_ids to service_line record_ids
    spatial_features.record_id = service_line.record_id;

    //Creating zip_block unordered_map
    //zip_code: block_start : block_end
    std::unordered_map<uint32_t, std::pair<uint32_t, uint32_t>> block_map;
    uint32_t block_start = 0;
    uint32_t block_end = 0;

    for(uint32_t i = 0; i < parcel_record.zip_code.size(); ++i) {
        if(parcel_record.zip_code[i] != 0) {
            block_start = i;
            break;
        }
    }

    for(uint32_t i = block_start; i < parcel_record.zip_code.size(); ++i) {

        if(parcel_record.zip_code[i] == 0) continue;

        if(i == parcel_record.zip_code.size() - 1) {
            block_end = i;
            block_map[parcel_record.zip_code[i]] = {block_start, block_end};
            break;
        }

        if(parcel_record.zip_code[i] != parcel_record.zip_code[i+1]) {

            block_end = i;
            block_map[parcel_record.zip_code[i]] = {block_start, block_end};

            block_start = i+1;
            block_end = i+1;
        }
    }

    
    //Fuzzy string matching loop, best matching parcel address matched with service lines as long as a certain
    //threshold is met.
    
    for(uint32_t i = 0; i < service_line.record_id.size(); ++i) {

        if(service_line.zip_code[i] == 0) continue;             //No checks for unknown zips

        if(block_map.find(service_line.zip_code[i]) == block_map.end()) continue; //No matching zip

        block_start = block_map[service_line.zip_code[i]].first;
        block_end = block_map[service_line.zip_code[i]].second;

        std::string_view serv_addr(
            service_line.addr_arena.data() + service_line.addr_ref[i].offset,
            service_line.addr_ref[i].length
        );

        float match_score = 0.0f;
        uint32_t winner = 0;
        for(uint32_t j = block_start; j <= block_end; ++j) {

            std::string_view parcel_addr(
                parcel_record.addr_arena.data() + parcel_record.addr_ref[j].offset,
                parcel_record.addr_ref[j].length
            );
            
            if( (service_line.addr_ref[i].street_hash == parcel_record.addr_ref[j].street_hash) && 
            (serv_addr == parcel_addr) ) {      //Checking serv_addr == parcel_addr in case of 64 bit hash collisions

                match_score = 1.0;
                winner = j;
            } else if(match_score < llf::myers_fuzzy_matcher(serv_addr, parcel_addr)) {
                match_score = llf::myers_fuzzy_matcher(serv_addr, parcel_addr);  //FIXME
                winner = j;
            }

            if(match_score == 1.0) break;

        }

        //At his point, every record in parcel_recordSOA has been checked against service line record[i]

        if(match_score < 0.7) continue; //address_match score was not high enough, leave service_line unmatched.

        spatial_features.matched_year_built[i] = parcel_record.year_built[winner];
        spatial_features.address_match_score[i] = match_score;
        
    }

    llf::SpatialNeighborIndex spatial_calculator;
    spatial_calculator.build(service_line);
    spatial_calculator.populate_spatial_neighbors(service_line, spatial_features);

    return spatial_features;

}