#include "MouseSettings.h"
#include <iostream>
void GetMouseSettings()
{
    BOOL swapped = GetSystemMetrics(SM_SWAPBUTTON);
    int mouseParams[3];
    SystemParametersInfo(SPI_GETMOUSE,0,&mouseParams,0);
    UINT dblClickTime = GetDoubleClickTime();
    UINT scrollLines=0; SystemParametersInfo(SPI_GETWHEELSCROLLLINES,0,&scrollLines,0);
    UINT speed=0; SystemParametersInfo(SPI_GETMOUSESPEED,0,&speed,0);
    bool accelEnabled = (mouseParams[2]!=0);
    std::cout<<"Button Swap        : "<<(swapped?"ON":"OFF")<<"\n";
    std::cout<<"Pointer Speed      : "<<speed<<" (1-20)\n";
    std::cout<<"Acceleration       : "<<(accelEnabled?"ON":"OFF")<<"\n";
    std::cout<<"Double-Click Time  : "<<dblClickTime<<" ms\n";
    std::cout<<"Scroll Lines/Wheel : "<<scrollLines<<"\n";
    std::cout<<"Mouse Thresholds   : accel1="<<mouseParams[0]<<" accel2="<<mouseParams[1]<<" acceleration="<<mouseParams[2]<<"\n";
}
