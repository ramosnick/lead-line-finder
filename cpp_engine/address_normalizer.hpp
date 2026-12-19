/*
Author: Nicholas Ramos
*/
#pragma once
#include <string>
#include <string_view>
#include <vector>
#include <iostream>

namespace llf {
    bool is_unit_marker(std::string_view token);

    void collapse_spaces(std::string &address);

    std::vector<std::string_view> tokenize(std::string_view address);

    void normalize_address(std::string &address);
}