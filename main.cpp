#include <iostream>
#include <vector>
#include<string>
#include "boost_demo.h"
#include "parse.h"
#include <nlohmann/json.hpp>
using namespace std;
using json = nlohmann::json;

int main() {
    vector<Candle> array = Buffer("ETHUSDT", "1d",100);
    PrintTable(array);

   /* vector<Candle> buffer = Buffer("BTCUSDT", "1d",10);

    for(auto& each:buffer){
        cout << each.timestamp<<" " << each.open <<" " << each.high <<" "<< each.low <<" "<< each.close<< endl;
    } */

}