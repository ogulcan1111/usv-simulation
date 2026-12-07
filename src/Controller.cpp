#include "Controller.hpp"
#include <spdlog/spdlog.h>

Controller::Controller(std::shared_ptr<SharedState> state,
                       std::unique_ptr<NavigationStrategy> strategy,
                       std::chrono::milliseconds period)
    : state_(std::move(state)), strategy_(std::move(strategy)), period_(period) {}

void Controller::start() {
    spdlog::info("Kontrolcu baslatiliyor");
    worker_ = std::jthread([this](std::stop_token token) { run(token); });
}

void Controller::stop() {
    if (!worker_.joinable()) return;
    worker_.request_stop();
    worker_.join();
    spdlog::info("Kontrolcu durduruldu");
}

void Controller::run(std::stop_token token) {
    const NavigationStrategy* strategy = strategy_.get();  // ham isaretci: sahiplik yok
    while (!token.stop_requested()) {
        Snapshot snap = state_->snapshot();
        Command cmd = strategy->decide(snap);
        state_->setCommand(cmd);
        spdlog::debug("Komut -> hiz: {:.2f}, donus: {:.2f} (mesafe: {:.2f})",
                      cmd.speed, cmd.heading_change, snap.distance);
        std::this_thread::sleep_for(period_);
    }
}
