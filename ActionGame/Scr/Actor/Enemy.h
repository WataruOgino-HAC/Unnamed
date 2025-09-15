#ifndef ENEMY_H_
#define ENEMY_H_

#include"Actor/Actor.h"
#include<array>

class Camera;

class Enemy :public Actor {
public:
    static void SetDrawCenter(const Actor* _center);

private:
    static std::shared_ptr<const Actor> M_DrawCenter;

    static const int M_LengthCount{ 2 };
    static const std::array< float, M_LengthCount> M_Lengths;
    std::array<bool, M_LengthCount> m_IsLengths{};

    static const float M_SimpleCollideLength;
    static const float M_ShadowMapLength;
    static const float M_AnimatedLength;
    static const float M_DeadLength;

protected:
    bool m_IsShadowMap{ false };
    bool m_IsAnimated{ false };

    bool m_IsInScreen{ true };

protected:
    void EnemyUpdate(float delta_time);

    bool IsLength(int _num)const;

private:
    void DrawUpdate(float delta_time);
};

#endif
