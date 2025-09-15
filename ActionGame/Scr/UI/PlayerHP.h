#ifndef PLAYER_HP_H_
#define PLAYER_HP_H_

#include"UI/Slider.h"

class PlayerHP :public Slider {
public:
    PlayerHP(const float* _playerHP, GSuint _field, GSuint _gage,
        const GSvector2& _pos, const float* _pollution = nullptr, const GSvector2& _sca = { 1.0f,1.0f }, const float _rot = 0.0f);

    virtual void Update(float delta_time)override;

    virtual void SetColor(const GScolor4& _color);

private:
    const float* M_PlayerHP{ nullptr };
    const float* M_Pollution{ nullptr };
    float m_MaxHP{ 0.0f };
};

#endif
