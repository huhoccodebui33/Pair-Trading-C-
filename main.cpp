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
    vector<Candle> BTC= Buffer("BTCUSDT", "1d",100);
    vector<Candle> ETH = Buffer("ETHUSDT", "1d",100);
    Spread s; CaculateSpread(s,BTC,ETH);
    PrintSpread(s);

    
   /* vector<Candle> buffer = Buffer("BTCUSDT", "1d",10);

    for(auto& each:buffer){
        cout << each.timestamp<<" " << each.open <<" " << each.high <<" "<< each.low <<" "<< each.close<< endl;
    } */

}