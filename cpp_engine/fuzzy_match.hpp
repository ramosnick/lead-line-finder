#pragma once
#include "spatial_store.hpp"

namespace llf {

    bool building_number_match(std::string sl_num, std::string_view pr_num);

    float winkler_fuzzy_matcher(std::string_view sl_street, std::string_view pr_street);

    float myers_fuzzy_matcher(std::string_view sl_street, std::string_view pr_street);

}