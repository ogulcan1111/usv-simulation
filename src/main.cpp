#include "Config.hpp"
#include "Controller.hpp"
#include "Logger.hpp"
#include "ScenarioGenerator.hpp"
#include "SensorFactory.hpp"
#include "SharedState.hpp"
#include "StrategyFactory.hpp"
#include <spdlog/spdlog.h>
#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

int main(int argc, char** argv) {
    try {
        const std::string configPath = (argc >= 2) ? argv[1] : "config/config.json";
        Config config(configPath);
        Logger::init(config);

        auto state = std::make_shared<SharedState>();

        Scenario scenario = ScenarioGenerator::generate(config);
        const EnvParams env{config.get<double>("physics", "meters_per_deg_lat"),
                            config.get<double>("physics", "arrival_radius_m"),
                            config.get<double>("physics", "vehicle_radius_m")};
        state->initEnvironment(env, scenario.start, scenario.goal,
                               config.get<double>("simulation", "start_heading_deg"),
                               std::move(scenario.obstacles));

        std::vector<std::unique_ptr<Sensor>> sensors;
        for (const auto& type : config.get<std::vector<std::string>>("simulation", "sensors")) {
            sensors.push_back(SensorFactory::create(type, config, state));
        }

        ControllerSettings settings{
            std::chrono::milliseconds(config.get<int>("navigation", "control_period_ms")),
            config.scaledPeriod("navigation", "control_period_ms"),
            config.get<std::string>("simulation", "telemetry_csv"),
            config.get<std::size_t>("simulation", "log_every_ticks")};
        Controller controller(state, StrategyFactory::create(config), settings);

        for (auto& s : sensors) s->start();
        controller.start();

        // Hedefe varis, carpisma ya da simulasyon suresi dolana kadar bekle
        const double durationS = config.get<double>("simulation", "duration_s");
        const auto poll = std::chrono::milliseconds(config.get<int>("simulation", "poll_ms"));
        while (state->outcome() == Outcome::Running && state->simTime() < durationS) {
            std::this_thread::sleep_for(poll);
        }

        controller.stop();
        for (auto& s : sensors) s->stop();

        switch (state->outcome()) {
            case Outcome::GoalReached:
                spdlog::info("SONUC: HEDEFE ULASILDI (sim suresi {:.1f}s)", state->simTime());
                break;
            case Outcome::Collision:
                spdlog::error("SONUC: ENGELE CARPILDI (sim suresi {:.1f}s)", state->simTime());
                break;
            default:
                spdlog::warn("SONUC: SURE DOLDU, hedefe ulasilamadi");
                break;
        }
    } catch (const std::exception& e) {
        std::cerr << "Hata: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
