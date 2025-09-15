#include "Config.h"

#include<GSgame.h>

GSvector2 Config::m_WindowSize{ 1.0f,1.0f };

GSvector2 Config::WindowSize()
{
    return GSvector2{ DefaultWindowSizeX * m_WindowSize.x,DefaultWindowSizeY * m_WindowSize.y };
}

GSvector2 Config::WindowSizeRatio()
{
    return m_WindowSize;
}

void Config::CalcWindowSize()
{
    m_WindowSize.x = float(gslib::Window::instance().get_width()) / DefaultWindowSizeX;
    m_WindowSize.y = float(gslib::Window::instance().get_height()) / DefaultWindowSizeY;
}
