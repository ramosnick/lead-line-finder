#pragma once

#include "nanoflann.hpp"
#include "spatial_store.hpp"
#include <memory>
#include <cmath>

namespace llf {

    constexpr double PI = 3.14159265358979323846;

    struct service_line_KDAdaptor {

        const llf::ServiceLineSOA& services;
        //Only points with lat/lon and known material will be used
        //tree_to_soa_index[i] = indexof(soa_point)
        std::vector<uint32_t> tree_to_soa_index;  
        
        //Reference lat and lon used to compute local coordinates
        /*Basically the tree maps everything in reference to the average 
        latitude and longitude accross your whole data set, this is so that
        basic pythagorean theorum can be used while minimizing distortions
        from the earths curvature (this only works because we are operating
        at small town/city scales, if we scaled this up to an entire state
        we would need to rethink our methodology).*/

        double ref_lat = 0.0;
        double ref_lon = 0.0;
        //Latitude distorts by a factor of cos(lat)
        double cos_ref_lat = 1.0; 

        size_t kdtree_get_point_count() const {return tree_to_soa_index.size();}
        double kdtree_get_pt(const size_t index, const size_t dim) const {
            if (dim == 0) {
                return (services.lon[tree_to_soa_index[index]] - ref_lon) * 111320.0 * cos_ref_lat;
            }
        
            return (services.lat[tree_to_soa_index[index]] - ref_lat) * 110540.0;
        }

        template
        <class BBOX> bool kdtree_get_bbox(BBOX&) const {return false;}

        //Constructor
        service_line_KDAdaptor(const llf::ServiceLineSOA& services) : services(services){};

    };

    using Tree = nanoflann::KDTreeSingleIndexAdaptor<
            nanoflann::L2_Simple_Adaptor<double, service_line_KDAdaptor>,
            service_line_KDAdaptor,
            2>; 

    class SpatialNeighborIndex {

        std::unique_ptr<service_line_KDAdaptor> lead_adaptor;
        std::unique_ptr<service_line_KDAdaptor> known_adaptor;
        std::unique_ptr<Tree> lead_tree;
        std::unique_ptr<Tree> known_tree;
        double ref_lat = 0.0;
        double ref_lon = 0.0;
        double cos_ref_lat = 0.0;

        public:

        const service_line_KDAdaptor* get_lead_adaptor() const noexcept {return lead_adaptor.get();}
        const service_line_KDAdaptor* get_known_adaptor() const noexcept {return known_adaptor.get();}
        const double get_ref_lat() const {return this->ref_lat;}
        const double get_ref_lon() const {return this->ref_lon;}
        const double get_cos_ref_lat() const {return this->cos_ref_lat;}

        void build(const llf::ServiceLineSOA& services) {
            //Building ref_lat/lon which is the average of all lat/lon values in services where coordinates exist
            double sum_lat = 0;
            double sum_lon = 0;
            uint32_t valid_points = 0;

            lead_tree.reset();
            known_tree.reset();
            lead_adaptor = std::make_unique<service_line_KDAdaptor>(services);
            known_adaptor = std::make_unique<service_line_KDAdaptor>(services);

            for(uint32_t i = 0; i < services.lat.size(); ++i) {
                if(services.lat[i] == 0.0 || services.lon[i] == 0) continue;

                sum_lat += services.lat[i];
                sum_lon += services.lon[i];
                valid_points++;

                if(services.all_mat[i] != llf::PipeMaterial::UNKNOWN)
                    known_adaptor->tree_to_soa_index.push_back(i);

                if(services.all_mat[i] == llf::PipeMaterial::LEAD)
                    lead_adaptor->tree_to_soa_index.push_back(i);
            }

            if (valid_points == 0) return;

            this->ref_lat = sum_lat/valid_points;
            this->ref_lon = sum_lon/valid_points;
            this->cos_ref_lat = std::cos((sum_lat)*(PI/180)/valid_points);

            lead_adaptor->ref_lat = this->ref_lat;
            lead_adaptor->ref_lon = this->ref_lon;
            lead_adaptor->cos_ref_lat = this->cos_ref_lat;

            known_adaptor->ref_lat = this->ref_lat;
            known_adaptor->ref_lon = this->ref_lon;
            known_adaptor->cos_ref_lat = this->cos_ref_lat;

            if(!lead_adaptor->tree_to_soa_index.empty()) {
                lead_tree = std::make_unique<Tree>(2, *lead_adaptor, nanoflann::KDTreeSingleIndexAdaptorParams(10));
                lead_tree->buildIndex();
            }
            if(!known_adaptor->tree_to_soa_index.empty()) {
                known_tree = std::make_unique<Tree>(2, *known_adaptor, nanoflann::KDTreeSingleIndexAdaptorParams(10));
                known_tree->buildIndex();
            }   

        }

        void populate_spatial_neighbors(const llf::ServiceLineSOA& services, llf::SpatialFeaturesSOA& features) const {

            //KDTree uses squared distances and returns squared distances when using radiusSearch
            double dist250 = 250*250; 
            double dist100 = 100*100;
            double dist50 = 50*50;

            std::vector<nanoflann::ResultItem<uint32_t, double>> buf; //Holds points from radius search <tree_index, dist_from_pt>
            
            for(uint32_t i = 0; i < services.lat.size(); ++i) {

                uint16_t confirmed_lead_50 = 0;
                uint16_t confirmed_lead_100 = 0;

                if(services.lat[i] == 0 || services.lon[i] == 0) continue;

                double queryPt[2] = {(services.lon[i] - this->ref_lon) * 111320.0 * cos_ref_lat,
                                    (services.lat[i] - this->ref_lat) * 110540.0};

                if(lead_tree != nullptr) {
                    uint32_t closest[2];
                    double distances[2];

                    features.confirmed_lead_250[i] = lead_tree->radiusSearch(
                                                &queryPt[0], 
                                                dist250, 
                                                buf, 
                                                nanoflann::SearchParameters(0.0f, false));

                    for(uint32_t j = 0; j < buf.size(); ++j) {

                        if(buf[j].second <= dist50) confirmed_lead_50++;
                        if(buf[j].second <= dist100) confirmed_lead_100++;
                        
                    }
                    
                    size_t howManyLead = lead_tree->knnSearch( //How many lead is literally only being used for this check right below
                                        &queryPt[0],
                                        2,
                                        &closest[0],
                                        &distances[0]
                                        );  
                    
                    if(lead_adaptor->tree_to_soa_index[closest[0]] == i && howManyLead == 2) {
                        features.nearest_lead_dist[i] = static_cast<float>(std::sqrt(distances[1]));
                    } else if(lead_adaptor->tree_to_soa_index[closest[0]] != i) {
                        features.nearest_lead_dist[i] = static_cast<float>(std::sqrt(distances[0]));
                    } 
                    //If the closest lead is itself and there was not 
                    //another lead in dataset then nearest lead dist 
                    //left at default value.
                    if(services.all_mat[i] == llf::PipeMaterial::LEAD) { 
                        features.confirmed_lead_250[i]--;
                        confirmed_lead_50--;
                        confirmed_lead_100--;
                    }
                }
                
                if(known_tree != nullptr) {
                    features.known_neighbors_250[i] = known_tree->radiusSearch(
                                                &queryPt[0],
                                                dist250,
                                                buf,
                                                nanoflann::SearchParameters(0.0f, false));

                    for(uint32_t j = 0; j < buf.size(); ++j) {

                        if(buf[j].second <= dist50) features.known_neighbors_50[i]++;
                        if(buf[j].second <= dist100) features.known_neighbors_100[i]++;
                        
                    }
                    if(services.all_mat[i] != llf::PipeMaterial::UNKNOWN) {
                            features.known_neighbors_50[i]--;
                            features.known_neighbors_100[i]--;
                            features.known_neighbors_250[i]--;
                    }
                }

                //If statements below guard against divide by zero errors
                if(features.known_neighbors_50[i] != 0)
                features.lead_ratio_50[i] = (static_cast<float>(confirmed_lead_50))
                                            /
                                            (features.known_neighbors_50[i]);

                if(features.known_neighbors_100[i] != 0)
                features.lead_ratio_100[i] = (static_cast<float>(confirmed_lead_100))
                                            /
                                            (features.known_neighbors_100[i]);

                if(features.known_neighbors_250[i] != 0)
                features.lead_ratio_250[i] = static_cast<float>((features.confirmed_lead_250[i]))
                                            /
                                            (features.known_neighbors_250[i]);
                                            
            }
        }

    };
}