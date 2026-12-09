#pragma once
#include "NavigationStrategy.hpp"
#include "SharedState.hpp"
#include <chrono>
#include <cstddef>
#include <fstream>
#include <memory>
#include <string>
#include <thread>

struct ControllerSettings {
    std::chrono::milliseconds simPeriod{};    // simulasyon saatindeki adim (dt)
    std::chrono::milliseconds sleepPeriod{};  // gercek bekleme (time_scale'e bolunmus)
    std::string csvPath;
    std::size_t logEveryTicks{};
};

class Controller {
public:
    Controller(std::shared_ptr<SharedState> state,
               std::unique_ptr<NavigationStrategy> strategy,
               ControllerSettings settings);
    ~Controller() { stop(); }

    void start();
    void stop();

private:
    void run(std::stop_token token);

    std::shared_ptr<SharedState> state_;
    std::unique_ptr<NavigationStrategy> strategy_;
    ControllerSettings settings_;
    std::ofstream csvFile_;
    std::jthread worker_;
};
