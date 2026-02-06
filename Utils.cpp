#pragma once
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

json readJson (const std::string& filename) {
    std::ifstream bookfile (filename);
    if (!bookfile.is_open ()) {
        std::cout << "File open failed\n";
        return json{ {"", json::array ()} };
    }

    json data;
    bookfile >> data;
    return data;
}