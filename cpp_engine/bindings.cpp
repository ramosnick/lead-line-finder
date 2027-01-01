#include <pybind11/pybind11.h>
#include <pybind11/native_enum.h>
#include <pybind11/numpy.h>
#include "contracts.hpp"
#include "spatial_store.hpp" 

namespace py = pybind11;
using namespace llf;

template<typename T>
py::array_t<T> view_member(const std::vector<T>& member, py::object owner) {
    
    auto arr = py::array_t<T> (member.size(), member.data(), std::move(owner));
    py::detail::array_proxy(arr.ptr())->flags &= ~py::detail::npy_api::NPY_ARRAY_WRITEABLE_;
    return arr;
}

PYBIND11_MODULE(lynxhack_spatial, module, py::mod_gil_not_used() ) {

    module.doc() = "CPP engine pybind plug in."; //Will elaborate later

    py::native_enum<PipeMaterial>(module, "PipeMaterial", "enum.Enum")
        .value("NON_LEAD", PipeMaterial::NON_LEAD)
        .value("LEAD", PipeMaterial::LEAD)
        .value("GRR", PipeMaterial::GRR)
        .value("UNKNOWN", PipeMaterial::UNKNOWN)
        .finalize();

    py::native_enum<VerificationSource>(module, "VerificationSource", "enum.Enum")
        .value("UNVERIFIED", VerificationSource::UNVERIFIED)
        .value("RECORD_BASED", VerificationSource::RECORD_BASED) 
        .value("VERIFIED_BY_DIG", VerificationSource::VERIFIED_BY_DIG)
        .finalize();

    py::class_<street_addr_ref>(module, "street_addr_ref")

        .def(py::init([](uint64_t street_hash,
                uint32_t offset,
                uint16_t length) {
                return street_addr_ref
                {
                    street_hash,
                    offset,
                    length
                };
            }),
                py::arg("street_hash") = 0,
                py::arg("offset") = 0,
                py::arg("length") = 0
            )

        .def_readonly("street_hash", &street_addr_ref::street_hash)
        .def_readonly("offset", &street_addr_ref::offset)
        .def_readonly("length", &street_addr_ref::length);

/*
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
*/

    py::class_<service_line_record>(module, "service_line_record")

        .def(py::init([](uint64_t record_id,
                std::string pwsid,
                std::string street_addr,
                uint32_t zip_code,
                double lat,
                double lon,
                uint16_t year_built,
                PipeMaterial util_mat,
                PipeMaterial cust_mat,
                PipeMaterial all_mat,
                VerificationSource verif_source) {
                
                return service_line_record
                {
                record_id, std::move(pwsid), std::move(street_addr), zip_code, lat, lon,
                year_built, util_mat, cust_mat, all_mat, verif_source
                };
            }),
                py::arg("record_id") = 0,
                py::arg("pwsid") = "",
                py::arg("street_addr") = "",
                py::arg("zip_code") = 0,
                py::arg("lat") = 0.0,
                py::arg("lon") = 0.0,
                py::arg("year_built") = 0,
                py::arg("util_mat") = PipeMaterial::UNKNOWN,
                py::arg("cust_mat") = PipeMaterial::UNKNOWN,
                py::arg("all_mat") = PipeMaterial::UNKNOWN,
                py::arg("verif_source") = VerificationSource::UNVERIFIED
            )

        .def_readwrite("record_id", &service_line_record::record_id)
        .def_readwrite("pwsid", &service_line_record::pwsid)
        .def_readwrite("street_addr", &service_line_record::street_addr)
        .def_readwrite("zip_code", &service_line_record::zip_code)
        .def_readwrite("lat", &service_line_record::lat)
        .def_readwrite("lon", &service_line_record::lon)
        .def_readwrite("year_built", &service_line_record::year_built)
        .def_readwrite("util_mat", &service_line_record::util_mat)
        .def_readwrite("cust_mat", &service_line_record::cust_mat)
        .def_readwrite("all_mat", &service_line_record::all_mat)
        .def_readwrite("verif_source", &service_line_record::verif_source);


/*
    struct parcel_record {

    uint64_t record_id = 0;
    std::string street_addr;
    uint32_t zip_code = 0;
    double lat = 0.0;
    double lon = 0.0;
    uint16_t year_built = 0;

    };
*/
    py::class_<parcel_record>(module, "parcel_record")

        .def(py::init([](uint64_t record_id,
                std::string street_addr,
                uint32_t zip_code,
                double lat,
                double lon,
                uint16_t year_built
            ) {
                return parcel_record
                {
                    record_id, std::move(street_addr), zip_code, lat, lon, year_built
                };
            }),
                py::arg("record_id") = 0,
                py::arg("street_addr") = "",
                py::arg("zip_code") = 0,
                py::arg("lat") = 0.0,
                py::arg("lon") = 0.0,
                py::arg("year_built") = 0
            )
    

        .def_readwrite("record_id", &parcel_record::record_id)
        .def_readwrite("street_addr", &parcel_record::street_addr)
        .def_readwrite("zip_code", &parcel_record::zip_code)
        .def_readwrite("lat", &parcel_record::lat)
        .def_readwrite("lon", &parcel_record::lon)
        .def_readwrite("year_built", &parcel_record::year_built);

/*
    struct spatial_features {

    uint64_t record_id = 0;             
    uint16_t matched_year_built = 0;    
    float address_match_score = 0.0f;    

    uint16_t known_neighbors_50 = 0;
    uint16_t known_neighbors_100 = 0;
    uint16_t known_neighbors_250 = 0;

    float lead_ratio_50 = -1.0f;         
    float lead_ratio_100 = -1.0f;        
    float lead_ratio_250 = -1.0f;        
    float nearest_lead_dist = -1.0f;     
    uint16_t confirmed_lead_250 = 0;     
    
};
*/

    py::class_<spatial_features>(module, "spatial_features")

        .def(py::init([](uint64_t record_id,
                uint16_t matched_year_built,
                float address_match_score,
                uint16_t known_neighbors_50,
                uint16_t known_neighbors_100,
                uint16_t known_neighbors_250,
                float lead_ratio_50,
                float lead_ratio_100,
                float lead_ratio_250,
                float nearest_lead_dist,
                uint16_t confirmed_lead_250
            ) {
                return spatial_features
                {
                    record_id, matched_year_built, address_match_score,
                    known_neighbors_50, known_neighbors_100, known_neighbors_250,
                    lead_ratio_50, lead_ratio_100, lead_ratio_250, nearest_lead_dist,
                    confirmed_lead_250
                };
            }),
                py::arg("record_id") = 0,
                py::arg("matched_year_built") = 0,
                py::arg("address_match_score") = 0.0f,
                py::arg("known_neighbors_50") = 0,
                py::arg("known_neighbors_100") = 0,
                py::arg("known_neighbors_250") = 0,
                py::arg("lead_ratio_50") = -1.0f,
                py::arg("lead_ratio_100") = -1.0f,
                py::arg("lead_ratio_250") = -1.0f,
                py::arg("nearest_lead_dist") = -1.0f,
                py::arg("confirmed_lead_250") = 0

            )

        .def_readonly("record_id", &spatial_features::record_id)
        .def_readonly("matched_year_built", &spatial_features::matched_year_built)
        .def_readonly("address_match_score", &spatial_features::address_match_score)

        .def_readonly("known_neighbors_50", &spatial_features::known_neighbors_50)
        .def_readonly("known_neighbors_100", &spatial_features::known_neighbors_100)
        .def_readonly("known_neighbors_250", &spatial_features::known_neighbors_250)
        .def_readonly("lead_ratio_50", &spatial_features::lead_ratio_50)
        .def_readonly("lead_ratio_100", &spatial_features::lead_ratio_100)
        .def_readonly("lead_ratio_250", &spatial_features::lead_ratio_250)
        .def_readonly("nearest_lead_dist", &spatial_features::nearest_lead_dist)
        .def_readonly("confirmed_lead_250", &spatial_features::confirmed_lead_250);

/*
    struct field_dig_event {

    std::chrono::year_month_day dig_date{};
    uint64_t record_id = 0;
    std::string street_addr;
    double lat = 0.0;
    double lon = 0.0;
    PipeMaterial util_mat = PipeMaterial::UNKNOWN;
    PipeMaterial cust_mat = PipeMaterial::UNKNOWN;

};

*/
    py::class_<field_dig_event>(module, "field_dig_event")

        .def(py::init([](uint64_t record_id,
                uint32_t dig_date,
                std::string street_addr,
                double lat,
                double lon,
                PipeMaterial util_mat,
                PipeMaterial cust_mat
            ) { 
                return field_dig_event
                {
                    record_id, dig_date, std::move(street_addr),
                    lat, lon, util_mat, cust_mat

                };
            }),
                py::arg("record_id") = 0,
                py::arg("dig_date") = 0,            //MMDDYYYY
                py::arg("street_addr") = "",
                py::arg("lat") = 0.0,
                py::arg("lon") = 0.0,
                py::arg("util_mat") = PipeMaterial::UNKNOWN,
                py::arg("cust_mat") = PipeMaterial::UNKNOWN
            
            )

        .def_readwrite("dig_date", &field_dig_event::dig_date)
        .def_readwrite("record_id", &field_dig_event::record_id)
        .def_readwrite("street_addr", &field_dig_event::street_addr)
        .def_readwrite("lat", &field_dig_event::lat)
        .def_readwrite("lon", &field_dig_event::lon)
        .def_readwrite("util_mat", &field_dig_event::util_mat)
        .def_readwrite("cust_mat", &field_dig_event::cust_mat);

/*
    struct prediction_record {

        uint64_t record_id = 0;
        std::string street_addr;
        double lat = 0.0;
        double lon = 0.0;
        float lead_prob = 0.0f;
        double dig_score = 0.0;

    };
*/

    py::class_<prediction_record>(module, "prediction_record")

        .def(py::init([](uint64_t record_id,
                std::string street_addr,
                double lat,
                double lon,
                float lead_prob,
                double dig_score
            ) {
                return prediction_record
                {
                    record_id, std::move(street_addr), lat, lon, lead_prob, dig_score
                };
            }),
                py::arg("record_id") = 0,
                py::arg("street_addr") = "",
                py::arg("lat") = 0.0,
                py::arg("lon") = 0.0,
                py::arg("lead_prob") = 0.0f,
                py::arg("dig_score") = 0.0
            )

        .def_readonly("record_id", &prediction_record::record_id)
        .def_readonly("street_addr", &prediction_record::street_addr)
        .def_readonly("lat", &prediction_record::lat)
        .def_readonly("lon", &prediction_record::lon)
        .def_readwrite("lead_prob", &prediction_record::lead_prob)
        .def_readwrite("dig_score", &prediction_record::dig_score);

        py::class_<SpatialFeaturesSOA>(module, "SpatialFeaturesSOA")

            .def_property_readonly("record_id", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.record_id, self);
            })

            .def_property_readonly("matched_year_built", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.matched_year_built, self);
            })

            .def_property_readonly("address_match_score", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.address_match_score, self);
            })

            .def_property_readonly("known_neighbors_50", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.known_neighbors_50, self);
            })

            .def_property_readonly("known_neighbors_100", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.known_neighbors_100, self);
            })

            .def_property_readonly("known_neighbors_250", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.known_neighbors_250, self);
            })

            .def_property_readonly("lead_ratio_50", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.lead_ratio_50, self);
            })

            .def_property_readonly("lead_ratio_100", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.lead_ratio_100, self);
            })

            .def_property_readonly("lead_ratio_250", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.lead_ratio_250, self);
            })

            .def_property_readonly("nearest_lead_dist", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.nearest_lead_dist, self);
            })

            .def_property_readonly("confirmed_lead_250", [](py::object self) {
                const auto& soa = self.cast<const llf::SpatialFeaturesSOA&>();
                return view_member(soa.confirmed_lead_250, self);
            });

        py::class_<ServiceLineSOA>(module, "ServiceLineSOA")

            .def(py::init<>())
            
            .def("push_back", [](ServiceLineSOA& self, const service_line_record& service_line) {
                self.push_back(service_line);},
                "Append a service line record to the SOA",
                py::arg("service_record"));

        py::class_<ParcelRecordSOA>(module, "ParcelRecordSOA")
                
                .def(py::init<>())

                .def("push_back", [](ParcelRecordSOA& self, const parcel_record& record) {
                    self.push_back(record);},
                    "Appending parcel_record to ParcelRecordSOA",
                    py::arg("parcel"));

        module.def( "zip_sort", &zip_sort,
                    "Sort each structure according to their zip_code",
                    py::arg("serviceSOA"),
                    py::arg("parcelSOA"));

        module.def( "populate_spatial_features", &populate_spatial_features,
                    "Creates a brand new SpatialFeaturesSOA object fully populated based off of ServiceLine and ParcelRecord info",
                    py::arg("serviceSOA"),
                    py::arg("parcelSOA"));
                
        
}

