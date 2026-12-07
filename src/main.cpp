#include "Config.hpp"
#include "Controller.hpp"
#include "Logger.hpp"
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
        if (argc < 2) {
            std::cerr << "Kullanim: " << argv[0] << " <config_yolu>\n";
            return 1;
        }
        Config config(argv[1]);
        Logger::init(config);

        auto state = std::make_shared<SharedState>();

        std::vector<std::unique_ptr<Sensor>> sensors;
        for (const auto& type : config.get<std::vector<std::string>>("simulation", "sensors")) {
            sensors.push_back(SensorFactory::create(type, config, state));
        }

        Controller controller(
            state, StrategyFactory::create(config),
            std::chrono::milliseconds(config.get<int>("navigation", "control_period_ms")));

        for (auto& s : sensors) s->start();
        controller.start();

        std::this_thread::sleep_for(
            std::chrono::seconds(config.get<int>("simulation", "duration_s")));

        controller.stop();
        for (auto& s : sensors) s->stop();

        spdlog::info("Simulasyon bitti");
    } catch (const std::exception& e) {
        std::cerr << "Hata: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
