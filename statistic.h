#pragma once
#include <string>
#include<vector>
#include "Struct_Components.h"



double mean(const std::vector<Candle>& obj);
double var(const std::vector<Candle>& obj);
double stddev(const std::vector<Candle>& obj); // 'std' is a namespace, avoid as function name
double cov(const std::vector<Candle>& obj1, const std::vector<Candle>& obj2);
double beta(const std::vector<Candle>& obj1, const std::vector<Candle>& obj2);
void CaculateSpread( Spread& s, std::vector<Candle>& obj1, std::vector<Candle>& obj2);
std::vector<double> calculateZScore(const Spread& s, int window);