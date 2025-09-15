#ifndef BOIDS_COLOR_H_
#define BOIDS_COLOR_H_

#include<gslib.h>

class BoidsColor {
public:
    BoidsColor(GScolor4 _color);
    BoidsColor(GSfloat r, GSfloat g, GSfloat b, GSfloat a);

    void SetIsUsing(bool flag);
    bool IsUseing()const;
    GScolor4 Color()const;

private:
    GScolor m_Color{ 1.0f,1.0f,1.0f,0.5f };
    bool m_IsUing{ false };
};

#endif
