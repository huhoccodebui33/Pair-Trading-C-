#include <iostream>
#include <string>

#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/ssl.hpp>

#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
namespace ssl = net::ssl;
using namespace std;

using tcp = net::ip::tcp;

std::string FetchData(const string& symbol, const string& timeframe, const int& limit) {
    try {
        net::io_context ioc;

        ssl::context ctx(ssl::context::tlsv12_client);

        tcp::resolver resolver(ioc);

        beast::ssl_stream<beast::tcp_stream> stream(ioc, ctx);

        auto const results =
            resolver.resolve("api.binance.com", "443");

        beast::get_lowest_layer(stream).connect(results);

        stream.handshake(ssl::stream_base::client);

        string target  = "/api/v3/klines?symbol="+ symbol + "&interval=" +timeframe+ "&limit=" +to_string(limit);
        http::request<http::string_body> req{ 
            http::verb::get,
           target,
            11
        };

        req.set(http::field::host, "api.binance.com");
        req.set(http::field::user_agent, "price-bot");

        http::write(stream, req);

        beast::flat_buffer buffer;
        http::response<http::dynamic_body> res;

        http::read(stream, buffer, res);

        beast::error_code ec;
        stream.shutdown(ec);

        return beast::buffers_to_string(res.body().data());
    }
    catch (std::exception& e) {
        return std::string("Error: ") + e.what();
    }
}
