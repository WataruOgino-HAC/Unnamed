#include "Score.h"

#include<GSgame.h>
#include<format>
#include<Config.h>

#include"GameManager.h"

using namespace std;

Score::Score(const GSvector2& _pos)
{
    m_Name = "Score";

    m_Transform.Position = _pos;
    m_Soukou.Position(_pos);
}

Score::~Score()
{
    GameManager::GetData().time = m_Score;
}

void Score::Update(float delta_time)
{
    m_Score = CLAMP(m_Score + delta_time / 60.0f, 0.0f, 999999);

    string text_{ format("Time:{:06.2f}",m_Score) };
    if (m_Score > 10000)text_ = { format("Time:{:06.0f}",m_Score) };
    else if (m_Score > 1000.0)text_ = { format("Time:{:06.1f}",m_Score) };

    m_Soukou.SetText(text_);

    m_Soukou.Position(GSvector2{ Config::DefaultWindowSizeX - m_Soukou.Length() - 64.0f ,m_Soukou.Position().y});
}

void Score::Draw() const
{
    m_Soukou.Draw();
}

void Score::SetParam(const std::string& _message, const void* _param)
{
}

const void* Score::GetParam() const
{
    return &m_Score;
}

float Score::GetTime() const
{
    return m_Score;
}
