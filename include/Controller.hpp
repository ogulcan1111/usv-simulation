#pragma once
#include "NavigationStrategy.hpp"
#include "SharedState.hpp"
#include <chrono>
#include <memory>
#include <thread>

class Controller {
public:
    Controller(std::shared_ptr<SharedState> state,
               std::unique_ptr<NavigationStrategy> strategy,
               std::chrono::milliseconds period);
    ~Controller() { stop(); }

    void start();
    void stop();

private:
    void run(std::stop_token token);

    std::shared_ptr<SharedState> state_;
    std::unique_ptr<NavigationStrategy> strategy_;
    std::chrono::milliseconds period_;
    std::jthread worker_;
};
