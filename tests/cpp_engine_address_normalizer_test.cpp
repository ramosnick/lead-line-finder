#include "address_normalizer.hpp"
#include <cassert>

int main() {

    std::string testString1 = "123 Maybell Street";
    std::string testString2 = "123/Maybell/Way";
    std::string testString3 = "12345 Nathan Boulevard #92  ";
    std::string testString4 = "6789 Michael Place UNIT 42";
    std::string testString5 = "8008 Nick avenue suite #82";
    std::string testString6 = "0123 CPP Lane Apartment #12";


    llf::normalize_address(testString1);
    assert(testString1 == "123 MAYBELL ST");
    std::cout << "Test 1: Passed" << std::endl;

    llf::normalize_address(testString2);
    assert(testString2 == "123 MAYBELL WAY");
    std::cout << "Test 2: Passed" << std::endl;

    llf::normalize_address(testString3);
    assert(testString3 == "12345 NATHAN BLVD");
    std::cout << "Test 3: Passed" << std::endl;

    llf::normalize_address(testString4);
    assert(testString4 == "6789 MICHAEL PL 42");
    std::cout << "Test 4: Passed" << std::endl;

    llf::normalize_address(testString5);
    assert(testString5 == "8008 NICK AVE");
    std::cout << "Test 5: Passed" << std::endl;

    llf::normalize_address(testString6);
    assert(testString6 == "0123 CPP LN");
    std::cout << "Test 6: Passed" << std::endl;
}