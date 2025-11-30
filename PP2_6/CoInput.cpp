#include <numeric>
#include <vector>

#include "CoAvaiter.h"
#include "CoInput.h"


CoInputTask CoInput()
{
    std::vector<float> values;

    auto ok = true;
    while (ok)
    {
        std::cout << "Input the number: ";
        auto r = 0.f;
        ok = (std::cin >> r).operator bool();
        if (ok)
        {
            values.push_back(r);
            if (values.size() > 10)
            {
                values.erase(values.begin());
            }

            const auto avg = std::accumulate(values.begin(), values.end(), 0.f) / values.size();
            std::cout << "Avg. of last 10 : " << avg << std::endl;

            co_await CoAwaiter{ values };
        }
        else
        {
            std::cout << "Wrong input, finish the work.";
        }
    }

    co_return;
}
