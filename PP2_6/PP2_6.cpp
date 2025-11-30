#include <iostream>
#include <string>

#include "CoInput.h"

void RunProgram()
{
    auto task = CoInput();
    while (!task.done())
    {
        std::cout << "Input was suspended. Press Enter to continue...";

        std::string str;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, str);

        task.resume();
    }
}

int main()
{
    try
    {
        RunProgram();
    }
    catch (std::exception ex)
    {
        std::cout << std::endl;
        std::cout << "Error:" << ex.what();
    }
}
