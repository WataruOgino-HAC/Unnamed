#include "ResultSlider.h"

ResultSlider::ResultSlider(GSuint _field, GSuint _slider1, GSuint _slider2, GSvector2 _pos, GSvector2 _scale, float _rot)
{
    m_Texture = { 3,UIParam() };

    m_Texture[Field] = _field;
    m_Texture[Slider1] = _slider1;
    m_Texture[Slider2] = _slider2;

    m_Texture[Slider1].Color = { 0.0f,1.0f,0.0f,1.0f };
    m_Texture[Slider2].Color = { 1.0f,1.0f,0.0f,1.0f };

    Initialize(_pos, _scale, _rot);
}

void ResultSlider::SetCenter(const GSvector2& _pos)
{
    for (auto& tex_ : m_Texture) {
        tex_.Center = _pos;
    }
}

void ResultSlider::Start()
{
    m_FlontValue = m_Value;
}

void ResultSlider::Update(float delta_time)
{
    MainUpdate(delta_time);

    UIParam& s2_{ m_Texture[Slider2] }; {
        s2_.Transform.Position = GSvector2{ 0.0f,0.0f };
        const auto size_{ gsGetTexture(s2_.ID) };
        s2_.Rect = GSrect{ 0.0f,0.0f,m_FlontValue * (GSfloat)size_->dwWidth,(GSfloat)size_->dwHeight };
    }
}
