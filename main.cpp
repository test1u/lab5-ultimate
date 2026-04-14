#include "crow.h"
#include <chrono>
#include <atomic>

int main() {
    crow::SimpleApp app;
    std::atomic<uint64_t> count{0};

    CROW_ROUTE(app, "/time")([&count](){
        count++;
        auto now = std::chrono::system_clock::now();
        auto unix_time = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count>
        crow::json::wvalue response;
        response["time"] = unix_time;
        return response;
    });

    CROW_ROUTE(app, "/metrics")([&count](){
        crow::json::wvalue response;
        response["count"] = count.load();
        return response;
    });

    app.port(3030).multithreaded().run();
}
