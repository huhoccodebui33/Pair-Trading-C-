#include <iostream>
#include <string>
#include "Struct_Components.h"
#include <nlohmann/json.hpp>
#include "boost_demo.h"

using namespace std;
using json = nlohmann::json;

vector<Candle> Buffer(const std::string& symbol, const std::string& timeframe, const int& limit){
    vector<Candle> v;
    string respone = FetchData(symbol, timeframe, limit);
    json data = json::parse(respone);

    for(auto& item : data){
        Candle obj;
        obj.timestamp = (item[0].get<long long>() / 1000);
        obj.open = stod(item[1].get<string>());
        obj.high = stod(item[2].get<string>());
        obj.low = stod(item[3].get<string>());
        obj.close = stod(item[4].get<string>());
        obj.volume = stod(item[5].get<string>());
        v.push_back(obj);
    }   
    return v;
}

void PrintTable(const vector<Candle>& data){
    
    cout << left
    << setw(22) <<"TimeStamp"
    << setw(12) << "Open"
    << setw(12)<< "High"
    << setw(12) << "Low"
    << setw(12) << "Close"
    << setw(15) <<"Volume"<< endl;
    cout<< string(85, '-') << endl;

    for(auto& each:data){
    cout << left
    << setw(22) << each.timestamp
    << setw(12) << each.open
    << setw(12)<< each.high
    << setw(12) << each.low
    << setw(12) <<  fixed << setprecision(2) <<each.close
    << setw(15) << fixed << setprecision(2) << each.volume << endl;
    }
}


void PrintSpread(const Spread& data){
    
    cout << left
    << setw(22) <<"TimeStamp"
    << setw(12) << "Different"
    <<  endl;
    cout<< string(85, '-') << endl;

    for(int i = 0; i < data.different.size(); i++){
        cout << left 
        << setw(22) << data.timestamp[i]
        << setw(12) << data.different[i]
        << endl;
    }
}
