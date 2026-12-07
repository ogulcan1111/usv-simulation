#pragma once
#include "SharedState.hpp"
#include <chrono>
#include <memory>
#include <string>
#include <thread>

class Sensor {
public:
    Sensor(std::string name, std::chrono::milliseconds period,
           std::weak_ptr<SharedState> state);
    virtual ~Sensor() = default;

    void start();
    void stop();

protected:
    virtual void sample(SharedState& state) = 0;
    std::string name_;

private:
    void run(std::stop_token token);

    std::chrono::milliseconds period_;
    std::weak_ptr<SharedState> state_;
    std::jthread worker_;
};
