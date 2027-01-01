#include "kd_tree.hpp"
#include "spatial_store.hpp"
#include "contracts.hpp"
#include <cassert>
#include <iostream>

using namespace llf;

double test1lats[8] = { 42.2800000,
                        42.2800000,
                        42.2803619,
                        42.2800000,
                        42.2800000,
                        42.2800000,
                        42.2781907,
                        42.2800000};

double test1lons[8] = { -83.7400000,
                        -83.7397572,
                        -83.7400000,
                        -83.7391501,
                        -83.7409713,
                        -83.7381788,
                        -83.7400000,
                        -83.7426711};

PipeMaterial test1mats[8] ={PipeMaterial::UNKNOWN,
                            PipeMaterial::LEAD,
                            PipeMaterial::NON_LEAD,
                            PipeMaterial::LEAD,
                            PipeMaterial::LEAD,
                            PipeMaterial::NON_LEAD,
                            PipeMaterial::NON_LEAD,
                            PipeMaterial::GRR};

float test1ExpectedDist[8]={0.000,
                            20.000,
                            40.000,
                            70.000,
                            80.000,
                            150.000,
                            200.000,
                            220.001};

uint16_t test1Known_50[8] = 
{
    2,
    1,
    1,
    0,
    0,
    0,
    0,
    0

};

uint16_t test1Known_100[8] = 
{
    4,
    3,
    3,
    3,
    2,
    1,
    0,
    0
};

uint16_t test1Known_250[8] = 
{
    7,
    6,
    6,
    5,
    6,
    5,
    5,
    3
};

uint16_t test1ConfirmedLead250[8] = 
{
    3,
    2,
    3,
    2,
    2,
    3,
    3,
    2
};

float test1Ratio_50[8] = 
{
    0.5000f,
    0.0000f,
    1.0000f,
    -1.0000f,
    -1.0000f,
    -1.0000f,
    -1.0000f,
    -1.0000f
};

float test1Ratio_100[8] = 
{
    0.7500f,
    0.6667f,
    1.0000f,
    0.3333f,
    0.5000f,
    1.0000f,
    -1.0000f,
    -1.0000f
};

float test1Ratio_250[8] = 
{
    0.4286f,
    0.3333f,
    0.5000f,
    0.4000f,
    0.3333f,
    0.6000f,
    0.6000f,
    0.6667f
};

float test1NearestLead[8] = 
{
    19.998f,
    50.002f,
    44.724f,
    50.002f,
    99.996f,
    79.998f,
    200.997f,
    139.999f
};

double test2lats[3] = { 42.2800000,
                        42.2800000,
                        42.2800000};

double test2lons[3] = { -83.7400000,
                        -83.7387858,
                        -83.7339292};

PipeMaterial test2mats[3] ={PipeMaterial::LEAD,
                            PipeMaterial::UNKNOWN,
                            PipeMaterial::LEAD};

float test2ExpectedDist[3]={0.000,
                            100.000,
                            500.000};
    
uint16_t test2Known_50[3] = 
{
    0,
    0,
    0
};

uint16_t test2Known_100[3] = 
{
    0,
    0,
    0
};

uint16_t test2Known_250[3] = 
{
    0,
    1,
    0
};

uint16_t test2ConfirmedLead250[3] = 
{
    0,
    1,
    0
};

float test2Ratio_50[3] = 
{
    -1.0000f,
    -1.0000f,
    -1.0000f
};

float test2Ratio_100[3] = 
{
    -1.0000f,
    -1.0000f,
    -1.0000f
};

float test2Ratio_250[3] = 
{
    -1.0000f,
    1.0000f,
    -1.0000f
};

float test2NearestLead[3] = 
{
    500.003f,
    100.004f,
    500.003f
};



void run_test_1() {

    ServiceLineSOA serviceSOA;
    SpatialFeaturesSOA featuresSOA;

    service_line_record sl11;
    service_line_record sl12;
    service_line_record sl13;
    service_line_record sl14;
    service_line_record sl15;
    service_line_record sl16;
    service_line_record sl17;
    service_line_record sl18;

    sl11.lat = test1lats[0];
    sl12.lat = test1lats[1];
    sl13.lat = test1lats[2];
    sl14.lat = test1lats[3];
    sl15.lat = test1lats[4];
    sl16.lat = test1lats[5];
    sl17.lat = test1lats[6];
    sl18.lat = test1lats[7];

    sl11.lon = test1lons[0];
    sl12.lon = test1lons[1];
    sl13.lon = test1lons[2];
    sl14.lon = test1lons[3];
    sl15.lon = test1lons[4];
    sl16.lon = test1lons[5];
    sl17.lon = test1lons[6];
    sl18.lon = test1lons[7];

    sl11.all_mat = test1mats[0];
    sl12.all_mat = test1mats[1];
    sl13.all_mat = test1mats[2];
    sl14.all_mat = test1mats[3];
    sl15.all_mat = test1mats[4];
    sl16.all_mat = test1mats[5];
    sl17.all_mat = test1mats[6];
    sl18.all_mat = test1mats[7];

    serviceSOA.push_back(sl11);
    serviceSOA.push_back(sl12);
    serviceSOA.push_back(sl13);
    serviceSOA.push_back(sl14);
    serviceSOA.push_back(sl15);
    serviceSOA.push_back(sl16);
    serviceSOA.push_back(sl17);
    serviceSOA.push_back(sl18);

    SpatialNeighborIndex spatial_neighbors;

    spatial_neighbors.build(serviceSOA);
    assert(std::abs(spatial_neighbors.get_ref_lat() - 42.2798191) < 1e-6);
    assert(std::abs(spatial_neighbors.get_ref_lon() - (-83.7400911)) < 1e-6);
    assert(std::abs(spatial_neighbors.get_cos_ref_lat() - 0.7398681) < 1e-6);
    std::cout << "TEST 1: lat/lon -> refs: SUCCESS" << std::endl;
    assert(spatial_neighbors.get_lead_adaptor() != nullptr);
    assert(spatial_neighbors.get_known_adaptor() != nullptr);
    std::cout << "TEST 1: Adaptors initialized..." << std::endl;

    featuresSOA.known_neighbors_50.resize(serviceSOA.lat.size());
    featuresSOA.known_neighbors_100.resize(serviceSOA.lat.size());
    featuresSOA.known_neighbors_250.resize(serviceSOA.lat.size());
    featuresSOA.lead_ratio_50.resize(serviceSOA.lat.size(), -1.0f);
    featuresSOA.lead_ratio_100.resize(serviceSOA.lat.size(), -1.0f);
    featuresSOA.lead_ratio_250.resize(serviceSOA.lat.size(), -1.0f);
    featuresSOA.confirmed_lead_250.resize(serviceSOA.lat.size());
    featuresSOA.nearest_lead_dist.resize(serviceSOA.lat.size(), -1.0f);

    spatial_neighbors.populate_spatial_neighbors(serviceSOA, featuresSOA);

    assert(featuresSOA.known_neighbors_50.size() == 8);
    std::cout << "TEST 1: known_neighbors_50 populated..." << std::endl;
    assert(featuresSOA.known_neighbors_100.size() == 8);
    std::cout << "TEST 1: known_neighbors_50 populated..." << std::endl;
    assert(featuresSOA.known_neighbors_250.size() == 8);
    std::cout << "TEST 1: known_neighbors_50 populated..." << std::endl;
    
    for (uint16_t i = 0; i < 8; ++i) {

        assert(featuresSOA.known_neighbors_50[i] == test1Known_50[i]);
        assert(featuresSOA.known_neighbors_100[i] == test1Known_100[i]);       
        assert(featuresSOA.known_neighbors_250[i] == test1Known_250[i]);

        assert(std::abs(featuresSOA.lead_ratio_50[i] - test1Ratio_50[i]) < 1e-4);
        assert(std::abs(featuresSOA.lead_ratio_100[i] - test1Ratio_100[i]) < 1e-4);
        assert(std::abs(featuresSOA.lead_ratio_250[i] - test1Ratio_250[i]) < 1e-4);

        assert(std::abs(featuresSOA.nearest_lead_dist[i] - test1NearestLead[i]) < 1e-2);
        assert(featuresSOA.confirmed_lead_250[i] == test1ConfirmedLead250[i]);
        
    }

    std::cout << "TEST 1: SOA members calculations: PASSED" << std::endl;
    std::cout << "\n\n\nTEST 1: PASSED\n\n" << std::endl;

}

void run_test_2() {

    SpatialFeaturesSOA featuresSOA;
    ServiceLineSOA serviceSOA;

    service_line_record sl21;
    service_line_record sl22;
    service_line_record sl23;

    sl21.lat = test2lats[0];
    sl21.lon = test2lons[0];
    sl21.all_mat = test2mats[0];

    sl22.lat = test2lats[1];
    sl22.lon = test2lons[1];
    sl22.all_mat = test2mats[1];

    sl23.lat = test2lats[2];
    sl23.lon = test2lons[2];
    sl23.all_mat = test2mats[2];

    serviceSOA.push_back(sl21);
    serviceSOA.push_back(sl22);
    serviceSOA.push_back(sl23);

    featuresSOA.known_neighbors_50.resize(serviceSOA.lat.size());
    featuresSOA.known_neighbors_100.resize(serviceSOA.lat.size());
    featuresSOA.known_neighbors_250.resize(serviceSOA.lat.size());
    featuresSOA.lead_ratio_50.resize(serviceSOA.lat.size(), -1.0f);
    featuresSOA.lead_ratio_100.resize(serviceSOA.lat.size(), -1.0f);
    featuresSOA.lead_ratio_250.resize(serviceSOA.lat.size(), -1.0f);
    featuresSOA.confirmed_lead_250.resize(serviceSOA.lat.size());
    featuresSOA.nearest_lead_dist.resize(serviceSOA.lat.size(), -1.0f);

    SpatialNeighborIndex spatial_neighbors;

    spatial_neighbors.build(serviceSOA);

    assert(std::abs(spatial_neighbors.get_ref_lat() - 42.2800000) < 1e-6);
    assert(std::abs(spatial_neighbors.get_ref_lon() - -83.7375717) < 1e-6);
    assert(std::abs(spatial_neighbors.get_cos_ref_lat() - 0.7398660) < 1e-6);
    std::cout << "TEST 2: lat/lons -> refs: PASSED" << std::endl;
    assert(spatial_neighbors.get_lead_adaptor() != nullptr);
    assert(spatial_neighbors.get_known_adaptor() != nullptr);
    std::cout << "TEST 2: Adaptors initialized..." << std::endl;

    spatial_neighbors.populate_spatial_neighbors(serviceSOA, featuresSOA);

    for(uint16_t i = 0; i < 3; ++i) {

        assert(featuresSOA.known_neighbors_50[i] == test2Known_50[i]);
        assert(featuresSOA.known_neighbors_100[i] == test2Known_100[i]);
        assert(featuresSOA.known_neighbors_250[i] == test2Known_250[i]);

        assert(std::abs(featuresSOA.lead_ratio_50[i] - test2Ratio_50[i]) < 1e-4);
        assert(std::abs(featuresSOA.lead_ratio_100[i] - test2Ratio_100[i]) < 1e-4);
        assert(std::abs(featuresSOA.lead_ratio_250[i] - test2Ratio_250[i]) < 1e-4);

        assert(featuresSOA.confirmed_lead_250[i] == test2ConfirmedLead250[i]);
        assert(std::abs(featuresSOA.nearest_lead_dist[i] - test2NearestLead[i]) < 1e-2);
    }

    std::cout << "TEST 2: PASSED" << std::endl;



    
}

int main() {
    run_test_1();
    run_test_2();
}

