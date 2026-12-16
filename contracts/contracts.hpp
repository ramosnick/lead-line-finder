#pragma once
#include <cstdint>
#include <string>
#include <chrono>

namespace llf {

enum class PipeMaterial : uint8_t {

    NON_LEAD=1,
    LEAD=2,
    GRR=3,      //Galvanized requiring replacement
    UNKNOWN=4


};

enum class VerificationSource : uint8_t {

    UNVERIFIED=1,       //Material is unknown or unconfirmed
    RECORD_BASED=2,     //From utility records/CSVs
    VERIFIED_BY_DIG=3   //Physically verified by field_dig_event

};

struct street_addr_ref {

    uint64_t street_hash = 0;
    uint32_t offset = 0;
    uint16_t lenght = 0;

};

struct service_line_record {

    uint64_t record_id = 0;
    std::string pwsid;
    std::string street_addr;
    uint32_t zip_code = 0;
    double lat = 0.0;
    double lon = 0.0;
    uint16_t year_built = 0;
    PipeMaterial util_mat = PipeMaterial::UNKNOWN;
    PipeMaterial cust_mat = PipeMaterial::UNKNOWN;
    PipeMaterial all_mat = PipeMaterial::UNKNOWN;
    VerificationSource verif_source = VerificationSource::UNVERIFIED;

};

struct parcel_record {

    uint64_t record_id = 0;
    std::string street_addr;
    uint32_t zip_code = 0;
    double lat = 0.0;
    double lon = 0.0;
    uint16_t year_built = 0;

};

struct spatial_features {

    uint64_t record_id = 0;             //Links back to service_line_record
    uint16_t matched_year_built = 0;    //year_built pulled from parcel_record
    float address_match_score = 0.0f;    //Confidence score from string matcher

    uint16_t known_neighbors_50 = 0;
    uint16_t known_neighbors_100 = 0;
    uint16_t known_neighbors_250 = 0;

    /*All distances below are in meters*/

    float lead_ratio_50 = -1.0f;         //Ratio of known_lead/(known_non_lead + known_lead).
    float lead_ratio_100 = -1.0f;        //Used by model to predict whether an
    float lead_ratio_250 = -1.0f;        //unknown will be lead.
    float nearest_lead_dist = -1.0f;     //Closest lead service_line_record
    uint16_t confirmed_lead_250 = 0;     /*How many neighbors within 250m are
                                         confirmed to have lead pipes?*/
    
};

struct field_dig_event {

    uint64_t record_id = 0;
    std::string pwsid;
    std::string street_addr;
    std::chrono::year_month_day dig_date{};
    double lat = 0.0;
    double lon = 0.0;
    PipeMaterial util_mat = PipeMaterial::UNKNOWN;
    PipeMaterial cust_mat = PipeMaterial::UNKNOWN;

};

struct prediction_record {

    uint64_t record_id = 0;
    std::string street_addr;
    double lat = 0.0;
    double lon = 0.0;
    float lead_prob = 0.0f;
    double dig_score = 0.0;

};

}   //namespace llf