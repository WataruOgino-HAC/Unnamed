#ifndef FOG_H_
#define FOG_H_

#include<gslib.h>

class Fog {
public:
    Fog() = default;

    void Load(GSuint _id);

    void Start();
    void Update(float delta_time);
    void Draw()const;

private:
    GSvector4 zbuffer_params(float near, float far)const;

private:
    GSuint ID{ 0 };

    float m_Near{ 0.3f };
    float m_Far{ 1000.0f };
    
    GScolor4 m_Color{ 0.984f,0.812f,0.451f,1.0f };
    float m_Start{ -64.0f };
    float m_End{ 256.0f };
};

#endif
