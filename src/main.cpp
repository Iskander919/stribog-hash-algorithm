/*
 * main.cpp
 *
 *  Created on: 27 нояб. 2025 г.
 *      Author: iskan
 */

#include "../inc/stribog.h"
#include <stdexcept>
#include <iostream>
#include <iomanip>

static uint8_t hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    throw std::invalid_argument("Invalid hex character");
}

std::vector<uint8_t> hex_to_vec8(const std::string &hex)
{
    if (hex.size() % 2 != 0)
        throw std::invalid_argument("Hex string must have even length");

    std::vector<uint8_t> result;
    result.reserve(hex.size() / 2);

    for (size_t i = 0; i < hex.size(); i += 2) {
        uint8_t hi = hex_value(hex[i]);
        uint8_t lo = hex_value(hex[i + 1]);
        result.push_back((hi << 4) | lo);
    }

    return result;
}
//---------------------------------------------------------------------//

int main() {

    //GOST control tests:
	//X             -
	//S             - ok
	//P             - ok
	//L             - ok
	//keys          - ok
	//Gn            - ok


	Stribog st;

	std::vector<uint8_t> msg   = hex_to_vec8("323130393837363534333231303938373635343332313039383736353433323130393837363534333231303938373635343332313039383736353433323130");
    std::vector<uint8_t> msg2  = hex_to_vec8("11323130393837363534333231303938373635343332313039383736353433323130393837363534333231303938373635343332313039383736353433323130");

    std::vector<uint8_t> result = st.getHash(msg);

    std::cout << "Message: \n";

    for(int i = 0; i < (int)msg.size(); i++) std::cout
    				<< std::hex
    				<< std::setw(2)
    				<< (int)msg[i] << " ";

    		std::cout << "\n";

    std::cout << "Hash: \n";

	for(int i = 0; i < (int)result.size(); i++) std::cout
				<< std::hex
				<< std::setw(2)
				<< (int)result[i] << " ";

		std::cout << "\n";

	return 0;

}

