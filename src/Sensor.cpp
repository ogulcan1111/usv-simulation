#include "Sensor.hpp"
#include <spdlog/spdlog.h>

Sensor::Sensor(std::string name, std::chrono::milliseconds period,
               std::weak_ptr<SharedState> state)
    : name_(std::move(name)), period_(period), state_(std::move(state)) {}

void Sensor::start() {
    spdlog::info("{} sensoru baslatiliyor", name_);
    worker_ = std::jthread([this](std::stop_token token) { run(token); });
}

void Sensor::stop() {
    if (!worker_.joinable()) return;
    worker_.request_stop();
    worker_.join();
    spdlog::info("{} sensoru durduruldu", name_);
}

void Sensor::run(std::stop_token token) {
    while (!token.stop_requested()) {
        auto state = state_.lock();
        if (!state) {
            spdlog::warn("{}: ortak durum yok edilmis, thread bitiyor", name_);
            break;
        }
        sample(*state);
        std::this_thread::sleep_for(period_);
    }
}
