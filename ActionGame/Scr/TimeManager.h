#ifndef TIME_H_
#define TIME_H_

#include<memory>

class TimeManager {
public:
    TimeManager();
    static TimeManager* Instance();

public:
    static float Delta_Time();
    static float DeltaTime();
    static float ToFrame(float _time);
    static float ToTime(float _time);

    static float FPS();

    void Update(float delta_time);

    void HitStop(float _rate, float _time);

    float StopTimer()const;
    float StopRate()const;

private:
    static std::unique_ptr<TimeManager> m_Instance;
    static float delta_time;
    static float m_FPS;

    bool m_IsStop{ false };
    float m_StopTimer{ 0.0f };
    float m_StopRate{ 1.0f };
};

#endif
