#include "MouseSettings.h"
#include "MouseControl.h"
#include <string>
#include <iostream>
#include <cstdlib>

int main(int argc, char* argv[])
{
    if (argc == 1)
    {
        GetMouseSettings();
        return 0;
    }
    for (int i = 1; i < argc; ++i)
    {
        std::string opt = argv[i];
        if (opt == "-h" || opt == "--help")
        {
            PrintHelp();
            return 0;
        }
        else if (opt == "-g" || opt == "--get")
        {
            GetMouseSettings();
        }
        else if ((opt == "-s" || opt == "--swap") && i + 1 < argc)
        {
            SwapMouseButtons(std::string(argv[++i]) == "on");
        }
        else if ((opt == "-S" || opt == "--speed") && i + 1 < argc)
        {
            SetMouseSpeed(std::atoi(argv[++i]));
        }
        else if ((opt == "-d" || opt == "--dblclick") && i + 1 < argc)
        {
            SetDoubleClickTimeMs(std::atoi(argv[++i]));
        }
        else if ((opt == "-l" || opt == "--scroll") && i + 1 < argc)
        {
            SetScrollLines(std::atoi(argv[++i]));
        }
        else if ((opt == "-a" || opt == "--accel") && i + 1 < argc)
        {
            SetAcceleration(std::string(argv[++i]) == "on");
        }
        else
        {
            std::cerr << "Invalid argument: " << opt << std::endl;
            PrintHelp();
            return 1;
        }
    }
    return 0;
}
