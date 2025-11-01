#include "MouseControl.h"
#include <iostream>
#include <string>

void SwapMouseButtons(bool swap)
{
    if(SystemParametersInfo(SPI_SETMOUSEBUTTONSWAP,swap,NULL,SPIF_UPDATEINIFILE|SPIF_SENDCHANGE))
        std::cout<<"Mouse buttons swapped: "<<(swap?"Left<->Right":"Normal")<<"\n";
    else std::cerr<<"Failed to swap mouse buttons.\n";
}

void SetMouseSpeed(int speed)
{
    if(speed<1||speed>20){ std::cerr<<"Speed must be 1-20.\n"; return;}
    if(SystemParametersInfo(SPI_SETMOUSESPEED,0,(PVOID)(INT_PTR)speed,SPIF_UPDATEINIFILE|SPIF_SENDCHANGE))
        std::cout<<"Mouse speed set to "<<speed<<"\n";
    else std::cerr<<"Failed to set mouse speed.\n";
}

void SetDoubleClickTimeMs(UINT timeMs)
{
    if(SystemParametersInfo(SPI_SETDOUBLECLICKTIME,timeMs,NULL,SPIF_UPDATEINIFILE|SPIF_SENDCHANGE))
        std::cout<<"Double-click time set to "<<timeMs<<" ms\n";
    else std::cerr<<"Failed to set double-click time.\n";
}

void SetScrollLines(UINT lines)
{
    if(SystemParametersInfo(SPI_SETWHEELSCROLLLINES,lines,NULL,SPIF_UPDATEINIFILE|SPIF_SENDCHANGE))
        std::cout<<"Scroll lines per wheel set to "<<lines<<"\n";
    else std::cerr<<"Failed to set scroll lines.\n";
}

void SetAcceleration(bool enable)
{
    int mouseParams[3];
    if(!SystemParametersInfo(SPI_GETMOUSE,0,&mouseParams,0)){ std::cerr<<"Failed to get acceleration.\n"; return;}
    if(enable){ mouseParams[0]=6; mouseParams[1]=10; mouseParams[2]=1;}
    else {mouseParams[0]=0; mouseParams[1]=0; mouseParams[2]=0;}
    if(SystemParametersInfo(SPI_SETMOUSE,0,&mouseParams,SPIF_UPDATEINIFILE|SPIF_SENDCHANGE))
        std::cout<<"Mouse acceleration "<<(enable?"enabled":"disabled")<<"\n";
    else std::cerr<<"Failed to change acceleration.\n";
}

void PrintHelp()
{
    std::cout << "Usage: mousecfg [options]\n\n";
    std::cout << "Options:\n";
    std::cout << "  -h, --help           Show this help message\n";
    std::cout << "  -g, --get            Display current mouse settings\n";
    std::cout << "  -s, --swap on|off    Swap left/right mouse buttons\n";
    std::cout << "  -S, --speed <1-20>   Set pointer speed (1=slow, 20=fast)\n";
    std::cout << "  -d, --dblclick <ms>  Set double-click time in milliseconds\n";
    std::cout << "  -l, --scroll <lines> Set number of lines per mouse wheel notch\n";
    std::cout << "  -a, --accel on|off   Enable or disable mouse acceleration\n";
    std::cout << std::endl;
}
