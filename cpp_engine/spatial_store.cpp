#include "spatial_store.hpp"
#include <functional>

void llf::ServiceLineSOA::push_back(const service_line_record& service_line) {

    /*
    record_id now recorded in SOA
    record_id index can now be looked up in id_to_index

    **id_to_index[record_id] = index of record_id**
    */

    id_to_index[service_line.record_id] = record_id.size(); 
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

    //FIXME: The hash needs to be of the normalized address not the raw address
    //Will address after normalizer is finished.
    addr_ref.push_back(
        street_addr_ref{hash_fn(service_line.street_addr),
            static_cast<uint32_t>(addr_arena.size()),
            static_cast<uint16_t>(service_line.street_addr.size())});
    addr_arena.insert(addr_arena.end(), service_line.street_addr.begin(), service_line.street_addr.end());

}

void llf::ParcelRecordSOA::push_back(const parcel_record& record) {

    id_to_index[record.record_id] = record_id.size();
    record_id.push_back(record.record_id);

    zip_code.push_back(record.zip_code);
    lat.push_back(record.lat);
    lon.push_back(record.lon);
    year_built.push_back(record.year_built);

    addr_ref.push_back(
        street_addr_ref{static_cast<uint64_t>(hash_fn(record.street_addr)),
            static_cast<uint32_t>(addr_arena.size()),
            static_cast<uint16_t>(record.street_addr.size())});
    addr_arena.insert(addr_arena.end(), record.street_addr.begin(), record.street_addr.end());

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