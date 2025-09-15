#include "BoidsColor.h"

BoidsColor::BoidsColor(GScolor4 _color)
{
    m_Color = _color;
    m_IsUing = false;
}

BoidsColor::BoidsColor(GSfloat r, GSfloat g, GSfloat b, GSfloat a):
    BoidsColor{ GScolor4{r,g,b,a} }
{
}

void BoidsColor::SetIsUsing(bool flag)
{
    m_IsUing = flag;
}

bool BoidsColor::IsUseing() const
{
    return m_IsUing;
}

GScolor4 BoidsColor::Color() const
{
    return m_Color;
}
