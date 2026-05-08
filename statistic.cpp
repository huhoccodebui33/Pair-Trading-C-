#include <iostream>
#include <cmath>
#include <vector>
#include "Struct_Components.h"
using namespace std;

double mean(vector<Candle>& obj){
    double x = 0;
    for(auto& each:obj) x += each.close;
    return x/obj.size();
}

double var(vector<Candle>& obj){
    double x = 0, avg = mean(obj);
    for(auto &each:obj) x += pow((avg - each.close),2);
    return x/(obj.size()-1);
}

double stddev(vector<Candle>& obj){
    return sqrt(var(obj));
}

double cov(vector<Candle>& obj1, vector<Candle>& obj2){
    double x = 0, meanA = mean(obj1), meanB = mean(obj2);
    for(int i = 0; i < obj1.size(); i++){
        x += (obj1[i].close - meanA) * (obj2[i].close - meanB);
    }
    return x/(obj1.size()-1);
}

double beta(vector<Candle>& obj1, vector<Candle>& obj2){
    return cov(obj1,obj2)/var(obj2);
}

void CaculateSpread( Spread& s, vector<Candle>& obj1, vector<Candle>& obj2){
        double B = beta(obj1,obj2);
        for(int i = 0; i < obj1.size(); i++){
            s.timestamp.push_back(obj1[i].timestamp);
            s.different.push_back(obj1[i].close - (B*obj2[i].close));
        }
    }


    
std::vector<double> calculateZScore(const Spread& s, int window) {
    size_t n = s.different.size();
    // Khởi tạo vector kết quả toàn số 0
    std::vector<double> z_scores(n, 0.0);

    // Nếu dữ liệu quá ít, không đủ để tạo một cửa sổ trượt thì trả về vector 0
    if (n < (size_t)window) {
        return z_scores;
    }

    // Bắt đầu trượt từ vị trí nến thứ 'window'
    for (size_t i = window; i < n; ++i) {
        
        // 1. Xác định phạm vi của cửa sổ (lấy 'window' nến trước nến hiện tại i)
        // Cửa sổ từ: i - window đến i - 1
        double sum = 0.0;
        for (size_t j = i - window; j < i; ++j) {
            sum += s.different[j];
        }
        double mean = sum / window;

        // 2. Tính Variance (Phương sai) của cửa sổ đó
        double sq_sum = 0.0;
        for (size_t j = i - window; j < i; ++j) {
            sq_sum += std::pow(s.different[j] - mean, 2);
        }
        // Dùng window - 1 cho chuẩn thống kê (Bessel's correction)
        double variance = sq_sum / (window - 1);
        double stddev = std::sqrt(variance);

        // 3. Tính Z-Score cho nến HIỆN TẠI (s.different[i])
        // Kiểm tra stddev > 0 để tránh lỗi chia cho 0 (khi thị trường đi ngang tuyệt đối)
        if (stddev > 1e-8) { 
            z_scores[i] = (s.different[i] - mean) / stddev;
        } else {
            z_scores[i] = 0.0;
        }
    }

    return z_scores;
}