#pragma once

// Only used as a common base class for all strategies
class BaseStrategy
{

public:
    BaseStrategy() = default;

    virtual ~BaseStrategy() noexcept = default;
};
