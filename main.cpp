#include "crow.h"
#include <ctime>
#include <atomic>

int main() {
    crow::SimpleApp app;
    
    std::atomic<int> request_count{0};

 
    CROW_ROUTE(app, "/time")([&request_count]() {
 
        request_count++;
        
        std::time_t now = std::time(nullptr);
        
 
        crow::json::wvalue x;
        x["time"] = static_cast<long long>(now);
        return x;
    });

 
    CROW_ROUTE(app, "/metrics")([&request_count]() {
        crow::json::wvalue x;
        x["count"] = request_count.load();
        return x;
    });

    app.port(3030).multithreaded().run();
}
