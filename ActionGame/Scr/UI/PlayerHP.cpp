#include "PlayerHP.h"

#include"UI/SoukouMinchoText.h"

#include"Assets.h"

PlayerHP::PlayerHP(const float* _playerHP, GSuint _field, GSuint _gage, const GSvector2& _pos, const float* _pollution, const GSvector2& _sca, const float _rot)
{
    m_Name = "PlayerHP";
    M_PlayerHP = _playerHP;
    m_MaxHP = (*M_PlayerHP);
    M_Pollution = _pollution;

    m_Texture = { 3,UIParam() };
    m_Texture[Field].ID = _field;
    m_Texture[Gauge].ID = _gage;
    m_Texture[Knob].ID = _gage;

    Initialize(_pos, _sca, _rot);
    m_Name = "PlayerHP";

    if (_pollution == nullptr) {
        m_Texture[Knob].IsEnable = false;
    }
    else {
        auto& knob_{ m_Texture[Knob] };
        auto& gauge_{ m_Texture[Gauge] };
        knob_.Center = { (float)gsGetTexture(knob_.ID)->dwWidth,0.0f };
        knob_.Rect = gauge_.Rect;
        knob_.Color = { 1.0f,0.0f,1.0f,0.25f };
    }
}

void PlayerHP::Update(float delta_time)
{
    if (M_PlayerHP == nullptr)return;

    m_Value = (*M_PlayerHP) / m_MaxHP;

    GScolor4& col_{ m_Texture[Gauge].Color };
    if (m_Value <= 0.25)
        col_ = { 1.0f,0.0,0.0,1.0f };
    else if (m_Value <= 0.5f)
        col_ = { 1.0f,1.0f,0.0f,1.0f };
    else
        col_ = { 0.0f,75.0f,0.25f,1.0f };

    MainUpdate(delta_time);

    auto& knob_{ m_Texture[Knob] };
    if (!knob_.IsEnable)return;
    float h_{ m_Texture[Field].Rect.right - m_Texture[Field].Rect.left };
    float val_{ (*M_Pollution) / m_MaxHP };
    knob_.Rect.left = h_ * (1.0f - val_);
    knob_.Transform.Position = GSvector2{ h_+knob_.Rect.left ,0.0f};
}

void PlayerHP::SetColor(const GScolor4& _color)
{
    m_Texture[Field].Color = _color;
}
