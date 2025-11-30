#pragma once

#include <coroutine>
#include <future>
#include <iostream>

class CoInputTask
{
public:
    struct promise_type;
    using THandle = std::coroutine_handle<promise_type>;

    struct promise_type
    {
        auto get_return_object()
        {
            return CoInputTask{ THandle::from_promise(*this) };
        }

        void unhandled_exception() { std::terminate(); }
        auto initial_suspend() noexcept { return std::suspend_never{}; }
        auto final_suspend() noexcept { return std::suspend_always{}; }
        void return_void() {}
    };


    CoInputTask(THandle h) : handle(h) {}
    CoInputTask(CoInputTask&& src) = default;
    CoInputTask(const CoInputTask&) = delete;
    CoInputTask& operator = (const CoInputTask&) = delete;
    CoInputTask& operator = (CoInputTask&&) = default;

    ~CoInputTask()
    {
        if (handle)
        {
            handle.destroy();
        }
    }

    bool done()
    {
        return !handle || handle.done();
    }

    void resume()
    {
        if (!done())
        {
            handle.resume();
        }
    }

    void wait()
    {
        while (done())
        {
            handle.resume();
        }
    }

private:
    THandle handle;
};

CoInputTask CoInput();
