#include "fuzzy_match.hpp"
#include "address_normalizer.hpp"
#include <cassert>

int main() {

    std::string test_strings[6] = { "123 Lion Heart Way",
                                    "123 Lion Hart Way",
                                    "456 Cutie Lane",
                                    "456 Kntiy Lane",
                                    "8008 myers street",
                                    "9001 bitmask boulevard" };
    
    //float myers_fuzzy_matcher(std::string_view sl_street, std::string_view pr_street);
    //void normalize_address(std::string &address);

    std::cout << "Test Strings:" << std::endl; 

    for(int i = 0; i < 6; ++i) {
        llf::normalize_address(test_strings[i]);
        std::cout << test_strings[i] << std::endl;
    }

    for(int i = 0; i < 6; i += 2) {
        float score = llf::myers_fuzzy_matcher(test_strings[i], test_strings[i+1]);

        std::cout << "\"" << test_strings[i] << "\" and \"" << test_strings[i+1] << "\" similarity score: " << score << std::endl;
    }


}