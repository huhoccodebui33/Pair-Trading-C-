#pragma once
#include <string>
#include<vector>
#include "Candle.h"
#include <nlohmann/json.hpp>

vector<Candle> Buffer(const std::string& symbol, const std::string& timeframe, const int& limit);
void PrintTable(const vector<Candle>& v);