#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Candle{
    time_t timestamp;
    double open, high, low, close, volume;
};
