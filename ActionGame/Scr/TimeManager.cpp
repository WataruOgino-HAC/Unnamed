#include "TimeManager.h"

#include<gslib.h>

std::unique_ptr<TimeManager> TimeManager::m_Instance{new TimeManager()};
float TimeManager::delta_time{ 0.0f };
float TimeManager::m_FPS{ 0.0f };

TimeManager::TimeManager()
{
}

TimeManager* TimeManager::Instance()
{
    return m_Instance.get();
}

float TimeManager::Delta_Time()
{
    return delta_time;
}

float TimeManager::DeltaTime()
{
    return delta_time / 60.0f;
}

float TimeManager::ToFrame(float _time)
{
    return _time * 60.0f;
}

float TimeManager::ToTime(float _time)
{
    return _time / 60.0f;
}

float TimeManager::FPS()
{
    return m_FPS;
}

void TimeManager::Update(float delta_time)
{
    this->delta_time = delta_time;
    m_FPS = 60.0f / delta_time;

    if (m_StopTimer > 0.0f) {
        this->delta_time *= m_StopRate;

        m_StopTimer -= delta_time;
        if (m_StopTimer <= 0.0f)m_IsStop = false;
    }
}

void TimeManager::HitStop(float _rate, float _time)
{
    if (m_IsStop)return;

    m_StopTimer = CLAMP(_time, 1.0f, 0.0f);
    m_StopRate = _rate;
    m_IsStop = true;
}

float TimeManager::StopTimer()const
{
    return m_StopTimer;
}

float TimeManager::StopRate()const
{
    return m_StopRate;
}
