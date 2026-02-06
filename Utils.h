#pragma once
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

json readJson (const std::string& filename);