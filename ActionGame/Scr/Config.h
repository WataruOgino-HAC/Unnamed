#ifndef Config_H_
#define Config_H_

#include"GSvector2.h"

class Config {
public:
    static const int
        DefaultWindowSizeX{ 1280 },
        DefaultWindowSizeY{ 720 };

    static GSvector2 WindowSize();
    static GSvector2 WindowSizeRatio();

    static void CalcWindowSize();

private:
    static GSvector2 m_WindowSize;
};

#endif
