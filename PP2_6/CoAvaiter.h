#pragma once

#include <coroutine>
#include <vector>

class CoAwaiter
{
public:
    CoAwaiter(const std::vector<float>& vals)
    {
        if (vals.size() >= 3)
        {
            auto v1 = vals[vals.size() - 1];
            auto v2 = vals[vals.size() - 2];
            auto v3 = vals[vals.size() - 3];

            wait = (v1 == v2) && (v2 == v3);
        }
    }

    bool await_ready() const noexcept { return !wait; }
    void await_suspend(std::coroutine_handle<>) noexcept { wait = false; }
    void await_resume() const noexcept {}

private:
    bool wait = false;
};
