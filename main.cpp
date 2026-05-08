#include <iostream>
#include <vector>
#include<string>
#include "boost_demo.h"
#include "parse.h"
#include "Struct_Components.h"
#include "statistic.h"
#include <nlohmann/json.hpp>
using namespace std;
using json = nlohmann::json;

int main() {
    vector<Candle> BTC= Buffer("BTCUSDT", "1d",30);
    vector<Candle> ETH = Buffer("ETHUSDT", "1d",30);
    Spread s; CaculateSpread(s,BTC,ETH);
    int window_size = 20;
    std::vector<double> final_z_scores = calculateZScore(s, window_size);

// In thử vài cái cuối xem sao
    for (size_t i = 0; i < final_z_scores.size(); ++i) {
        std::cout << "Time: " << s.timestamp[i] 
                << " | Z-Score: " << final_z_scores[i] << std::endl;
    }
}