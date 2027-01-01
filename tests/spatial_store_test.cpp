#include "spatial_store.hpp"
#include "contracts.hpp"
#include <cassert>
#include <iostream>
#include <cmath>

static void check_stage_1(const llf::SpatialFeaturesSOA& feat, size_t n) {
    assert(feat.record_id.size() == n);
    assert(feat.matched_year_built.size() == n);
    assert(feat.address_match_score.size() == n);

    for(size_t i = 0; i < n; ++i) {
        assert(feat.known_neighbors_50[i] == 0);
        assert(feat.known_neighbors_100[i] == 0);
        assert(feat.known_neighbors_250[i] == 0);
        assert(feat.confirmed_lead_250[i] == 0);
        assert(feat.lead_ratio_50[i] == -1.0f);
        assert(feat.lead_ratio_100[i] == -1.0f);
        assert(feat.lead_ratio_250[i] == -1.0f);
        assert(feat.nearest_lead_dist[i] == -1.0f);
    }
}

static void test_empty_and_0_zips() {
    llf::ParcelRecordSOA parcels;
    llf::ServiceLineSOA services;

    llf::service_line_record sl1;
    sl1.record_id = 1;
    sl1.street_addr = "100 Main Street";
    sl1.zip_code = 80109;
    sl1.year_built = 0;
    services.push_back(sl1);

    llf::SpatialFeaturesSOA feats = llf::populate_spatial_features(services, parcels);
    assert(feats.record_id[0] == 1);
    assert(feats.matched_year_built[0] == 0);
    assert(feats.address_match_score[0] == 0.0f);
    check_stage_1(feats, 1);

    //Resetting both SOAs to be empty...
    parcels = llf::ParcelRecordSOA{};
    services = llf::ServiceLineSOA{};
    
    llf::service_line_record sl2;
    sl2.street_addr = "100 Main Street";
    sl2.zip_code = 0;
    services.push_back(sl2);

    llf::parcel_record parcel1;
    parcel1.zip_code = 0;
    parcel1.year_built = 1950;
    parcel1.street_addr = "100 Main Street";
    parcels.push_back(parcel1);

    llf::zip_sort(services, parcels);
    feats = llf::populate_spatial_features(services, parcels);
    check_stage_1(feats, 1);

    assert(feats.matched_year_built[0] == 0);
    assert(feats.address_match_score[0] == 0.0f);
    std::cout << "test_empty_and_0_zips: PASSED" << std::endl;

    

}

static void test_exact_normalized_match() {
    llf::ParcelRecordSOA parcels;
    llf::ServiceLineSOA services;

    llf::service_line_record s1{};
    llf::parcel_record parcel{};

    s1.street_addr = "123 North Grupp Boulevard";
    s1.zip_code = 80109;

    parcel.street_addr = "123 N GRUPP BLVD";
    parcel.zip_code = 80109;
    parcel.year_built = 2022;

    services.push_back(s1);
    parcels.push_back(parcel);
    auto feats = llf::populate_spatial_features(services, parcels);
    check_stage_1(feats, 1);

    assert(feats.matched_year_built[0] == 2022);
    assert(feats.address_match_score[0] == 1.0f);  
    std::cout << "test_exact_normalized_match: PASSED" << std::endl; 

}

static void test_fuzzy_string_typo() {
    llf::ServiceLineSOA services{};
    llf::ParcelRecordSOA parcels{};

    llf::service_line_record service;
    llf::parcel_record parcel;

    service.street_addr = "500 N GUPMAN ST";
    service.zip_code = 80109;
    parcel.street_addr = "500 N GUPMN ST";
    parcel.zip_code = 80109;
    parcel.year_built = 2022;

    services.push_back(service);
    parcels.push_back(parcel);
    auto feats = llf::populate_spatial_features(services, parcels);

    assert(feats.address_match_score[0] < 1 && feats.address_match_score[0] >= 0.7f);
    assert(feats.matched_year_built[0] == 2022);
    std::cout << "test_fuzzy_string_typo: PASSED" << std::endl;

}

static void test_house_number_gate() {
    auto parcels = llf::ParcelRecordSOA{};
    auto services = llf::ServiceLineSOA{};

    llf::service_line_record service;
    llf::parcel_record parcel;

    service.street_addr = "123 Main Road";
    parcel.street_addr = "213 Main Road";
    service.zip_code = 80109;
    parcel.zip_code = 80109;
    parcel.year_built = 2022;

    services.push_back(service);
    parcels.push_back(parcel);

    auto feats = llf::populate_spatial_features(services, parcels);

    assert(feats.address_match_score[0] == 0);
    assert(feats.matched_year_built[0] == 0);
    std::cout << "test_house_number_gate(1): PASSED" << std::endl;

    parcel.street_addr = "123 Main Road";
    services.push_back(service);
    parcels.push_back(parcel);
    feats = llf::populate_spatial_features(services, parcels);

    assert(feats.address_match_score[1] == 1);
    assert(feats.matched_year_built[1] == 2022);
    std::cout << "test_house_number_gate(2): PASSED" << std::endl;
}

static void test_unsorted_zips() {
    llf::ServiceLineSOA services;
    llf::ParcelRecordSOA parcels;

    llf::service_line_record service1;
    llf::service_line_record service2;
    llf::service_line_record service3;

    service1.zip_code = 80109;
    service2.zip_code = 80107;
    service3.zip_code = 80108;

    service1.record_id = 1;
    service2.record_id = 2;
    service3.record_id = 3;

    service1.street_addr = "124 N Main ST";
    service2.street_addr = "124 N Main ST";
    service3.street_addr = "124 N Main ST";

    llf::parcel_record parcel1;
    llf::parcel_record parcel2;

    parcel1.street_addr = "124 N Main ST";
    parcel2.street_addr = "124 N Main ST"; 
    
    parcel1.zip_code = 80107;
    parcel2.zip_code = 80108;

    parcel1.year_built = 2005;
    parcel2.year_built = 2022;

    services.push_back(service1);
    services.push_back(service2);
    services.push_back(service3);

    parcels.push_back(parcel1);
    parcels.push_back(parcel2);

    llf::zip_sort(services, parcels);

    auto feats = llf::populate_spatial_features(services, parcels);

    assert(feats.matched_year_built[0] == 2005);
    assert(feats.matched_year_built[1] == 2022);
    assert(feats.matched_year_built[2] == 0);

    assert(feats.address_match_score[0] == 1.0f);
    assert(feats.address_match_score[1] == 1.0f);
    assert(feats.address_match_score[2] == 0);

    std::cout << "test_unsorted_zips: PASSED" << std::endl;

}

static void test_single_parcel_blocks() {
    llf::ParcelRecordSOA parcels;
    llf::ServiceLineSOA services;

    llf::parcel_record zero_parcel1;
    llf::parcel_record zero_parcel2;

    zero_parcel1.year_built = 1900;
    zero_parcel2.year_built = 1900;

    llf::parcel_record parcel1;
    llf::parcel_record parcel2;
    llf::parcel_record parcel3;

    parcel1.zip_code = 80101;
    parcel2.zip_code = 80102;
    parcel3.zip_code = 80103;

    zero_parcel1.street_addr = "10 Oak St";
    zero_parcel2.street_addr = "10 Oak St";

    parcel1.year_built = 1910;
    parcel2.year_built = 1920;
    parcel3.year_built = 1930;

    parcel1.street_addr = "10 Oak St";
    parcel2.street_addr = "10 Oak St";
    parcel3.street_addr = "10 Oak St";

    llf::service_line_record service1;
    llf::service_line_record service2;
    llf::service_line_record service3;

    service1.zip_code = 80101;
    service2.zip_code = 80102;
    service3.zip_code = 80103;

    service1.street_addr = "10 Oak St";
    service2.street_addr = "10 Oak St";
    service3.street_addr = "10 Oak St";

    parcels.push_back(zero_parcel1);
    parcels.push_back(zero_parcel2);
    parcels.push_back(parcel1);
    parcels.push_back(parcel2);
    parcels.push_back(parcel3);

    services.push_back(service1);
    services.push_back(service2);
    services.push_back(service3);

    llf::zip_sort(services, parcels);

    auto feats = llf::populate_spatial_features(services, parcels);

    assert(feats.matched_year_built[0] == 1910);
    assert(feats.matched_year_built[1] == 1920);
    assert(feats.matched_year_built[2] == 1930);
    std::cout <<"test_single_parcel_block: PASSED" << std::endl;
    
}

static void test_hyphenated_house_nums() {
    llf::ParcelRecordSOA parcels;
    llf::ServiceLineSOA services;

    llf::parcel_record parcel;
    llf::service_line_record service;

    parcel.street_addr = "3960-66 S Mariposa St";
    service.street_addr = "3960-66 S Mariposa St";

    parcel.zip_code = 80110;
    service.zip_code = 80110;

    parcel.year_built = 1948;

    parcels.push_back(parcel);
    services.push_back(service);
    //Both addresses should match up right now

    service.street_addr = "3960 S Mariposa St";

    services.push_back(service);

    auto feats = llf::populate_spatial_features(services, parcels);

    assert(feats.matched_year_built[0] == 1948); //Addresses matched
    assert(feats.matched_year_built[1] == 0); //Addresses did not match
    std::cout << "test_hyphenated_house_nums: PASSED" << std::endl;

}

static void test_normalizer_and_spatial_neighbors() {

    uint64_t expected_record_id[4] = {
        1,
        2,
        3,
        4
    };

    uint16_t expected_year_built[4] = {
        1925,
        1932,
        0,
        0
    };

    float expected_match_score[4] = {
        1.0f, 
        1.0f, 
        0.0f, 
        0.0f
    };

    uint16_t expected_known_50[4] = {
        1,
        0,
        0,
        0
    };

    uint16_t expected_known_100[4] = {
        2,
        1,
        2,
        1
    };

    uint16_t expected_known_250[4] = {
        3,
        2,
        2,
        2
    };

    float expected_ratio_50[4] = {
        1.0f,
        -1.0f,
        -1.0f,
        -1.0f
    };

    float expected_ratio_100[4] = {
        0.5f,
        0.0f,
        1.0f,
        0.0f
    };

    float expected_ratio_250[4] = {
        2.0/3.0,
        0.5f,
        1.0f,
        0.5f
    };

    float expected_nearest_lead[4] = {
        22.108f,
        143.702f,
        55.270f,
        143.70f
    };

    uint16_t expected_confirmed_lead[4] = {
        2,
        1,
        2,
        1
    };

    llf::ParcelRecordSOA parcels;
    llf::ServiceLineSOA services;

    llf::service_line_record sl1;
    sl1.record_id=1;
    sl1.street_addr="100 North Main ST";
    sl1.pwsid="MI0000220";
    sl1.zip_code=48104;
    sl1.lat=42.280000;
    sl1.lon=-83.740000;
    sl1.all_mat=llf::PipeMaterial::UNKNOWN;

    llf::service_line_record sl2;
    sl2.record_id=2;
    sl2.pwsid="MI0000220";
    sl2.street_addr="102 North Main Street";
    sl2.zip_code=48104;
    sl2.lat=42.280200;
    sl2.lon=-83.740000;
    sl2.util_mat=llf::PipeMaterial::LEAD;
    sl2.all_mat=llf::PipeMaterial::LEAD;
    sl2.verif_source=llf::VerificationSource::VERIFIED_BY_DIG;

    llf::service_line_record sl3;
    sl3.record_id=3;
    sl3.pwsid="MI0000220";
    sl3.street_addr="104 North Main ST";
    sl3.zip_code=48104;
    sl3.lat=42.280700;
    sl3.lon=-83.740000;
    sl3.util_mat=llf::PipeMaterial::NON_LEAD;
    sl3.all_mat=llf::PipeMaterial::NON_LEAD;
    sl3.verif_source=llf::VerificationSource::RECORD_BASED;

    llf::service_line_record sl4;
    sl4.record_id=4;
    sl4.pwsid="MI0000220";
    sl4.street_addr="106 North Main STreet";
    sl4.zip_code=48104;
    sl4.lat=42.281500;
    sl4.lon=-83.740000;
    sl4.util_mat=llf::PipeMaterial::LEAD;
    sl4.all_mat=llf::PipeMaterial::LEAD;
    sl4.verif_source=llf::VerificationSource::VERIFIED_BY_DIG;

    llf::parcel_record p1;
    p1.record_id=101;
    p1.street_addr="100 n Main ST";
    p1.zip_code=48104;
    p1.lat=42.280000;
    p1.lon=-83.740000;
    p1.year_built=1925;

    llf::parcel_record p2;
    p2.record_id=102;
    p2.street_addr="102 N Main ST";
    p2.zip_code=48104;
    p2.lat=42.280200;
    p2.lon=-83.740000;
    p2.year_built=1932;

    services.push_back(sl1);
    services.push_back(sl2);
    services.push_back(sl3);
    services.push_back(sl4);

    parcels.push_back(p1);
    parcels.push_back(p2);

    llf::zip_sort(services, parcels);
    llf::SpatialFeaturesSOA features = llf::populate_spatial_features(services, parcels);

    for(uint8_t i = 0; i < features.record_id.size(); ++i) {
        assert(features.record_id[i] == expected_record_id[i]);
        assert(features.matched_year_built[i] == expected_year_built[i]);
        assert(std::abs(features.address_match_score[i] - expected_match_score[i]) < 1e-4f);
        assert(features.known_neighbors_50[i] == expected_known_50[i]);
        assert(features.known_neighbors_100[i] == expected_known_100[i]);
        assert(features.known_neighbors_250[i] == expected_known_250[i]);
        assert(std::abs(features.lead_ratio_50[i] - expected_ratio_50[i]) < 1e-4);
        assert(std::abs(features.lead_ratio_100[i] - expected_ratio_100[i]) < 1e-4);
        assert(std::abs(features.lead_ratio_250[i] - expected_ratio_250[i]) < 1e-4);
        assert(std::abs(features.nearest_lead_dist[i] - expected_nearest_lead[i]) < 1e-2);
        assert(features.confirmed_lead_250[i] == expected_confirmed_lead[i]);

    }

    std::cout << "test_normalizer_and_spatial_neighbors(): PASSED" << std::endl;
    
}

int main() {

    test_empty_and_0_zips();
    test_exact_normalized_match();
    test_fuzzy_string_typo();
    test_house_number_gate();
    test_unsorted_zips();
    test_single_parcel_blocks();
    test_hyphenated_house_nums();
    test_normalizer_and_spatial_neighbors();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}