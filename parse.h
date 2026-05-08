#pragma once
#include <string>
#include<vector>
#include "Struct_Components.h"
#include <nlohmann/json.hpp>

std::vector<Candle> Buffer(const std::string& symbol, const std::string& timeframe, const int& limit);
void PrintTable(const std::vector<Candle>& v);
void PrintSpread(const Spread& data);