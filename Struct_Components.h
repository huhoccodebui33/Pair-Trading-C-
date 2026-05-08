#pragma once
#include <iostream>
#include <string>
#include <vector>

struct Candle{
    time_t timestamp;
    double open, high, low, close, volume;
};

struct Spread{
    std::vector<time_t> timestamp;
    std::vector<double> different;
};