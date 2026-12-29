//Author - Nicholas Ramos

//#include "spatial_store.cpp"
#include "address_normalizer.hpp"
#include <cctype>
#include <algorithm>
#include <array>
#include <unordered_map>
#include <unordered_set>

namespace llf {
    static const std::unordered_map<std::string_view, std::string_view> normalizer = {
        {"NORTH", "N"},
        {"NTH", "N"},
        {"NRTH", "N"},
        {"NRTHWST", "NW"},
        {"NWEST", "NW"},
        {"NORTHW", "NW"},
        {"WEST", "W"},
        {"WST", "W"},
        {"SOUTHWEST", "SW"},
        {"STHWST", "SW"},
        {"SOUTHW", "SW"},
        {"SWEST", "SW"},
        {"WESTSOUTH", "SW"},
        {"SOUTH", "S"},
        {"STH", "S"},
        {"SOUT", "S"},
        {"SOUTHEAST", "SE"},
        {"SEAST", "SE"},
        {"STHEST", "SE"},
        {"EASTSOUTH", "SE"},
        {"SOUTHE", "SE"},
        {"EAST", "E"},
        {"EST", "E"},
        {"NORTHEAST", "NE"},
        {"NORTHE", "NE"},
        {"EASTNORTH", "NE"},
        {"NRTHEAST", "NE"},
        {"NTHEST", "NE"},
        {"NEAST", "NE"},

        //Street abbreviations

        {"STREET", "ST"},
        {"STR", "ST"},
        {"STRT", "ST"},
        {"AVENUE", "AVE"},
        {"AVEN", "AVE"},
        {"AV", "AVE"},
        {"BOULEVARD", "BLVD"},
        {"BVD", "BLVD"},
        {"BLV", "BLVD"},
        {"LOOP", "LP"},
        {"ROAD", "RD"},
        {"DRIVE", "DR"},
        {"DRIV", "DR"},
        {"LANE", "LN"},
        {"COURT", "CT"},
        {"CRT", "CT"},
        {"PLACE", "PL"},
        {"PLC", "PL"},
        {"CIRCLE", "CIR"},
        {"CIRC", "CIR"},
        {"TERRACE", "TER"},
        {"TERR", "TER"},
        {"PARKWAY", "PKWY"},
        {"PKW", "PKWY"},
        {"HIGHWAY", "HWY"},
        {"TRAIL", "TRL"},
        {"WY", "WAY"}

    };

    static const std::unordered_set<std::string_view> unit_markers = {

        "APT",
        "APARTMENT",
        "UNIT",
        "BLD",
        "BUILDING",
        "BLDG",
        "SUITE",
        "STE",
        "FL",
        "FLOOR",
        "ROOM",
        "RM",
        "LOT"

    };

    bool is_unit_marker(std::string_view token) {

        if(token.front() == '#') return true;
        if(unit_markers.find(token) != unit_markers.end()) return true;
        return false;

    }

    void collapse_spaces(std::string &address) {

        const std::unordered_set<char> characters = {',', '.', '/', '\'', ':'};

        //Tabs and newlines being replaced with spaces
        std::replace_if(address.begin(), address.end(),
            [](unsigned char c) {return std::isspace(c);}, ' ');    

        //Replacing all punctuation with a ' ' character
        std::replace_if(address.begin(), address.end(), [characters](unsigned char c)
            {return (characters.find(c) != characters.end());}, ' ');

        auto spaces = std::unique(address.begin(), address.end(), 
        [](char a, char b) {return a == ' ' && b == ' ';});

        //Spaces now collapsed
        address.erase(spaces, address.end());

        //Removing beginning and trailing spaces
        if(!address.empty() && address.back() == ' ') {
            address.pop_back();
        }

        if(!address.empty() && address.front() == ' ') {
            address.erase(address.begin());
        }

    }

    std::vector<std::string_view> tokenize(std::string_view address) {

        std::vector<std::string_view> tokens;

        size_t start = 0;

        while(start < address.size()) {

            size_t position = (address.find_first_of(' ', start));
            size_t len = (position == std::string_view::npos) ? 
            (address.size() - start) : (position - start);

            std::string_view token = address.substr(start, len);
            tokens.push_back(token);

            if (position == std::string_view::npos) {
                break;
            }

            start = position + 1;
        }

        return tokens;

    }

    void normalize_address(std::string &address) {

        collapse_spaces(address);

        //Converting to uppercase
        std::transform(address.begin(), address.end(), address.begin(),
            [](unsigned char c) {return std::toupper(c);});

        std::string_view addr_view = address;

        std::vector<std::string_view> tokenized = tokenize(addr_view);
        std::string new_addr;

        for (auto token : tokenized) {

            if(is_unit_marker(token)) continue;

            auto iter = normalizer.find(token);

            if(!new_addr.empty()) new_addr.push_back(' ');
            new_addr += (iter != normalizer.end()) ? iter->second : token;

        }

        address = new_addr; 

    }
}

