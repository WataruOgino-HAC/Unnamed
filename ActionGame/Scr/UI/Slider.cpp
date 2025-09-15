#include "Slider.h"

#include"GSmathf.h"

Slider::Slider(GSuint _fieldID, GSuint _coverID, GSuint _knobID, GSvector2 _position, GSvector2 _scale, float _rotation, const GScolor4 _color)
{
    m_Texture = { 3, UIParam() };

    m_Texture[Field].ID = _fieldID;
    m_Texture[Gauge].ID = _coverID;
    m_Texture[Knob].ID = _knobID;

    Initialize(_position, _scale, _rotation);
    m_Texture[Gauge].Color = _color;
}

Slider::Slider(GSuint _fieldID, GSuint _coverID, GSvector2 _position, GSvector2 _scale, float _rotation, const GScolor4 _color)
{
    m_Texture = { 3, UIParam() };

    m_Texture[Field].ID = _fieldID;
    m_Texture[Gauge].ID = _coverID;
    m_Texture[Knob].ID = -1;
    m_Texture[Knob].IsEnable = false;

    Initialize(_position, _scale, _rotation);
    m_Texture[Gauge].Color = _color;
}

void Slider::SetCenter(const GSvector2& _pos)
{
    m_Texture[Field].Center = _pos;
    m_Texture[Gauge].Center = _pos;
}

void Slider::MainUpdate(float delta_time)
{
    if (m_Texture.size() < 3)return;

    m_Value = CLAMP(m_Value, 0.0f, 1.0f);
    UIParam& knob_{ m_Texture[Knob] };
    UIParam& field_{ m_Texture[Field] };
    UIParam& gauge_{ m_Texture[Gauge] };

    GSvector2 cPos_{ 0.0f,(field_.Rect.top - field_.Rect.bottom) };
    GSvector2 fVec_{ 0.0f,0.0f }; {
        float h_{ field_.Rect.right - field_.Rect.left };
        float v_{ field_.Rect.bottom - field_.Rect.top };
        if (h_ > v_) {
            fVec_ = { h_,0.0f };
            gauge_.Rect.right = h_ * m_Value;
        }
        else if (h_ < v_) {
            fVec_ = { 0.0f,v_ };
            gauge_.Rect.bottom = v_ * m_Value;
        }
        else fVec_ = { 0.0f ,0.0f };
    }
    GSvector2 rot_{ 0.0f,0.0f }; {
        rot_.x = { gsCos(m_Transform.Rotation) };
        rot_.y = { gsSin(m_Transform.Rotation) };
    }

    if (knob_.IsEnable) {
        knob_.Transform.Position.x = field_.Transform.Position.x;
        knob_.Transform.Position.y = field_.Transform.Position.y + cPos_.y / 2.0f;
        knob_.Transform.Position += (rot_ + fVec_) * m_Value;
    }

    gauge_.Transform.Position = field_.Transform.Position;
}

void Slider::Initialize(const GSvector2& _position, const GSvector2& _scale, float _rotation)
{
    m_Transform.Position = _position;
    m_Transform.Scale = _scale;
    m_Transform.Rotation = _rotation;

    for (auto& tex_ : m_Texture) {
        GStexture* t_{ gsGetTexture(tex_.ID) };
        if (t_ == nullptr)continue;

        tex_.Rect = { 0,0, (float)t_->dwWidth,(float)t_->dwHeight };
        if (&tex_ == &m_Texture[Knob])
            tex_.Center = { (float)(t_->dwWidth / 2.0f),(float)(t_->dwHeight / 2.0f) };
    }

    m_Name = "Slider";
}

void Slider::Update(float delta_time)
{
    MainUpdate(delta_time);
}

void Slider::Draw() const
{
    for (const auto& tex_ : m_Texture) {
        if (!tex_.IsEnable)continue;

        GSvector2 pos_{ m_Transform.Position + tex_.Transform.Position };
        GSvector2 sca_{ m_Transform.Scale * tex_.Transform.Scale };
        float rot_{ m_Transform.Rotation + tex_.Transform.Rotation };

        DrawSprite2D(tex_.ID, &pos_, &tex_.Rect, &tex_.Center, &tex_.Color, &sca_, rot_);
    }
}

float& Slider::Value()
{
    return m_Value;
}

float Slider::Value() const
{
    return m_Value;
}
