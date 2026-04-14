#include "crow.h"
#include <chrono>

int main() {
    crow::SimpleApp app;

    CROW_ROUTE(app, "/time")([](){
        auto now = std::chrono::system_clock::now();
        auto unix_time = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count>
        crow::json::wvalue response;
        response["time"] = unix_time;
        return response;
    });

    app.port(3030).multithreaded().run();
}
