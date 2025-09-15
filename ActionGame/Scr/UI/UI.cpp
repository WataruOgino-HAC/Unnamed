#include "UI.h"

#include<GSgame.h>
#include<Config.h>

GSvector2 UI::m_WindowSize{ 1.0,1.0f };

void UI::Start()
{
}

void UI::Update(float _deltaTime)
{
}

void UI::Draw() const
{
}

const GSvector2 UI::Position() const
{
    return m_Transform.Position;
}

void UI::Position(const GSvector2& _pos)
{
    m_Transform.Position = _pos;
}

GSvector2& UI::Scale()
{
    return m_Transform.Scale;
}

float& UI::Rotation()
{
    return  m_Transform.Rotation;
}

void UI::SetCenter(const GSvector2& _pos)
{
}

std::string UI::Name() const
{
    return m_Name;
}

bool UI::IsEnable() const
{
    return m_IsEnable;
}

void UI::IsEnable(bool flag)
{
    m_IsEnable = flag;
}

void UI::OnDelete()
{
    m_IsDelete = true;
}

bool UI::IsDelete() const
{
    return m_IsDelete;
}

void UI::SetParam(const std::string& message, const void* param)
{
}

const void* UI::GetParam() const
{
    return nullptr;
}

void UI::SetColor(const GScolor4& _color)
{
}

void UI::DrawSprite2D(GSuint ID, const GSvector2* pos, const GSrect* rect, const GSvector2* center, const GScolor* color, const GSvector2* scale, float rotation) const
{
    const GSvector2& p{ Config::WindowSizeRatio() };
    GSvector2
        pos_ = pos != nullptr ? GSvector2{ pos->x, pos->y } : GSvector2{ 0,0 },
        scale_ = scale != nullptr ? GSvector2{ scale->x,scale->y } : GSvector2{ 1,1 };

    pos_ = { pos_.x * p.x,pos_.y * p.y };
    scale_ = { scale_.x * p.x,scale_.y * p.y };

    gsDrawSprite2D(ID, &pos_, rect, center, color, &scale_, rotation);
}

UI::UIParam& UI::UIParam::operator=(GSuint id)
{
    ID = id;
    return *this;
}
