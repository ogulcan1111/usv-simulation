#pragma once
#include "SharedState.hpp"

class NavigationStrategy {
public:
    virtual ~NavigationStrategy() = default;
    virtual Command decide(const Snapshot& snapshot) const = 0;
};
