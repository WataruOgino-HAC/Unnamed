#ifndef GOAL_H_
#define GOAL_H_

#include"Actor/Actor.h"

#include"GameManager.h"
#include"InputController.h"
#include"Rendering/AnimatedMesh.h"

class Goal :public Actor {
public:
    Goal(IWorld* world, const GSvector3 _pos, float _spawanTime = 30.0f, float _isGoalTime = 60.0f);
    ~Goal();

    virtual void start()override;
    virtual void update(float delta_time);
    virtual void draw()const override;
    virtual void draw_gui()const override;

    virtual void react(Actor& _other)override;

private:
    AnimatedMesh m_Mesh{ 0 };

    std::shared_ptr<const Actor> M_Player{ nullptr };

    GameManager* m_GameManager{ GameManager::GetInstance() };
    InputController& m_Input{ GameManager::GetInput() };

    float m_Timer{ 0.0f };

    float m_EnableTime{ 0.0f };
    bool m_IsEnable{ false };
    float m_IsGoalTime{ 0.0f };
    bool m_IsCanGoal{ false };
    bool m_IsOnPlayer{ false };

    GSuint m_BuffEffect{ 0 };
};

#endif
