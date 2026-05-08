#include <iostream>
#include <cmath>
#include <vector>
#include "Struct_Components.h"
using namespace std;

double mean(vector<Candle> obj){
    double x = 0;
    for(auto& each:obj) x += each.close;
    return x/obj.size();
}

double var(vector<Candle> obj){
    double x = 0, avg = mean(obj);
    for(auto &each:obj) x += pow((avg - each.close),2);
    return x/(obj.size()-1);
}

double stddev(vector<Candle> obj){
    return sqrt(var(obj));
}

double cov(vector<Candle> obj1, vector<Candle> obj2){
    double x = 0, meanA = mean(obj1), meanB = mean(obj2);
    for(int i = 0; i < obj1.size(); i++){
        x += (obj1[i].close - meanA) * (obj2[i].close - meanB);
    }
    return x/(obj1.size()-1);
}

double beta(vector<Candle>obj1, vector<Candle> obj2){
    return cov(obj1,obj2)/var(obj2);
}

void CaculateSpread( Spread& s, vector<Candle> obj1, vector<Candle> obj2){
        double B = beta(obj1,obj2);
        for(int i = 0; i < obj1.size(); i++){
            s.timestamp.push_back(obj1[i].timestamp);
            s.different.push_back(obj1[i].close - (B*obj2[i].close));
        }
    }