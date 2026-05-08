cmake_minimum_required(VERSION 3.10)
project(BitcoinAlgoBot)

set(CMAKE_CXX_STANDARD 20)

# 1. Tìm Boost (nếu ông vẫn muốn dùng)
find_package(Boost REQUIRED COMPONENTS system)

find_package(OpenSSL REQUIRED)

find_package(nlohmann_json CONFIG REQUIRED)
add_executable(BitcoinBot main.cpp boost_demo.cpp parse.cpp statistic.cpp
)

# 3. Nối tất cả vào dự án
target_link_libraries(BitcoinBot PRIVATE 
    Boost::system  
    OpenSSL::SSL
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)