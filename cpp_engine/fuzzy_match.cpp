#include "fuzzy_match.hpp"
#include "address_normalizer.hpp"

namespace llf {

    /*
    Using Jaro Winkler metric to evaluate similarity:

    Jaro similarity = 

    if no letters match then 0, otherwise:
    1/3((m/|s1|) + (m/|s2|) + (m-t)/m) where...
    m = num matching characters
    t = num transpositions (mismatches/2)
    |s1/s2| = length of s1 or s2

    Jaro Winkler = 

    JaroSim + l*p*(1 - JaroSim) where...
    l = length of matching prefix up to a preditirmined max
    p = scaling factor (usually 0.1 by default)

    Step by Step:
    1. Check if s1 == s2 if so return 1.0
    2. Calculate matching_window = (max(|s1|, |s2|)/2) - 1
    3. Loop through s1 only, for each element...
        - Start at leftmost element of s2 within matching_window
        - If characters match: set both bitmask positions to 1 and break
    4. Tally matching characters in s1 (it matches s2 so don't count both)
    5. Calculate t (mismatches/2)
    6. Calculate Jaro Similarity
    7. Calculate l:
        - Loop s1 and COMPARE DIRECTLY with s2, DO NOT USE BITMASK
        - Stop at specified cap
        - l = len(common prefix) up to specified cap
    8. Calculate winkler int_score
    */

    float winkler_fuzzy_matcher(std::string_view sl_street, std::string_view pr_street) {

        return 0.0;

    }

    /*
    Bitwise Myers Fuzzy Match:
    1. Allocate bit masks of max(len(|s1|), len|s2|) for vertical
    offsets
    Vp is set to all ones
    Vn is set to all 0s
    
    Then for every column...
    1. Calculate your diagonal offset for every cell in column
    2. Use diagonal to calculate horizontal offsets
    3. Update int_score
    4. Shoft horizontal offsets left,
    then use horizontal offsets to recalculate vertical offsets

    For more specifics please checkout this landmark paper where the 
    Myers Bitwise Edit Distance algorithm was first proposed:
    https://www.gersteinlab.org/courses/452/09-spring/pdf/Myers.pdf

    */

    float myers_fuzzy_matcher(std::string_view sl_street, std::string_view pr_street) {

        auto sl_tokens = llf::tokenize(sl_street);
        auto pr_tokens = llf::tokenize(pr_street);

        //If building #s don't match, don't match addrs
        if(sl_tokens[0] != pr_tokens[0]) return 0.0f;

        uint64_t bit_patterns[256] = {};

        for(size_t i = 0 ; i < sl_street.size(); ++i) {
            auto ch = static_cast<unsigned char>(sl_street[i]);
            bit_patterns[ch] |= (1ULL << i);
        }
        /*Now every bit mask/pattern corresponding to a character has 
        a 1 at every position that character is present in sl_street*/
        const uint64_t last_bit = 1ULL << (sl_street.size() - 1);
        uint64_t Pv = ~0ULL;
        uint64_t Nv = 0ULL;
        int int_score = sl_street.size();

        for(size_t i = 0; i < pr_street.size(); ++i) {

            //Step 1
            auto ch = static_cast<unsigned char>(pr_street[i]);
            uint64_t character = (bit_patterns[ch]);
            uint64_t Xv = (character | Nv);
            uint64_t diagonal = (((character & Pv) + Pv) ^ Pv) | character | Nv;

            //Step 2
            uint64_t Ph = Nv | ~(diagonal | Pv);
            uint64_t Nh = Pv & diagonal;

            //Step 3
            if(Ph & last_bit) {
                int_score++;
            } else if (Nh & last_bit) {
                int_score--;
            }

            //Step 4
            Ph <<= 1;
            Ph |= 1ULL;
            Nh <<= 1;
            Pv = Nh | ~(Xv | Ph);
            Nv = Ph & Xv;

        }

        float score = static_cast<float>(int_score);



        return (1.0 - (score/std::max(pr_street.size(), sl_street.size())));

    }

}