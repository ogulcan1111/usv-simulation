#include "Controller.hpp"
#include <spdlog/spdlog.h>
#include <iomanip>

Controller::Controller(std::shared_ptr<SharedState> state,
                       std::unique_ptr<NavigationStrategy> strategy,
                       ControllerSettings settings)
    : state_(std::move(state)), strategy_(std::move(strategy)), settings_(std::move(settings)) {
    csvFile_.open(settings_.csvPath);
    if (csvFile_.is_open()) {
        csvFile_ << "time_s,true_lat,true_lon,gps_lat,gps_lon,heading_deg,distance_m,speed_mps,turn_rate_dps\n";
    }
}

void Controller::start() {
    spdlog::info("Kontrolcu baslatiliyor");
    worker_ = std::jthread([this](std::stop_token token) { run(token); });
}

void Controller::stop() {
    if (!worker_.joinable()) return;
    worker_.request_stop();
    worker_.join();
    if (csvFile_.is_open()) csvFile_.close();
    spdlog::info("Kontrolcu durduruldu");
}

void Controller::run(std::stop_token token) {
    const NavigationStrategy* strategy = strategy_.get();  // ham isaretci: sahiplik yok
    const double dt = std::chrono::duration<double>(settings_.simPeriod).count();
    std::size_t tick = 0;

    while (!token.stop_requested() && state_->outcome() == Outcome::Running) {
        state_->updateKinematics(dt);
        const Snapshot snap = state_->snapshot();
        const Command cmd = strategy->decide(snap);
        state_->setCommand(cmd);

        if (csvFile_.is_open()) {
            csvFile_ << std::fixed << std::setprecision(6)
                     << snap.sim_time << ","
                     << snap.true_position.latitude << ","
                     << snap.true_position.longitude << ","
                     << snap.gps.latitude << ","
                     << snap.gps.longitude << ","
                     << std::setprecision(2)
                     << snap.heading_deg << ","
                     << snap.distance << ","
                     << cmd.speed << ","
                     << cmd.heading_change << "\n";
        }

        if (tick % settings_.logEveryTicks == 0) {
            spdlog::info("t={:.1f}s | Konum: ({:.6f}, {:.6f}) | Yon: {:.1f} | Mesafe: {:.1f}m | Hiz: {:.1f}m/s",
                         snap.sim_time, snap.true_position.latitude, snap.true_position.longitude,
                         snap.heading_deg, snap.distance, cmd.speed);
        }
        ++tick;
        std::this_thread::sleep_for(settings_.sleepPeriod);
    }
}
