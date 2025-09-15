#ifndef ACTION_H_
#define ACTION_H_

#include<GStransform.h>
#include<string>

#include"GameManager.h"
#include"InputController.h"

#include"Collision/SeveralSphere.h"
#include"Rendering/AnimatedMesh.h"

class IWorld;
class Actor;
class ActionManager;

class Action {
public:
    Action() = default;
    virtual ~Action() = default;

    void Manager(ActionManager* _manager);

    virtual void Start();
    virtual void Update(float _delta_time);

    virtual std::string Name()const;
    virtual void Reset();

    virtual void Open() {};
    virtual void Close() {};

    int GetCount()const;

    virtual void PowerUP();
    virtual void PowerDown();

    bool IsBrake()const;

    Action(const Action& other) = delete;
    Action& operator=(const Action&) = delete;

protected:
    ActionManager* Manager()const;

    bool IsAction(bool _flag);
    bool IsAction();

    bool IsMove(bool _flag);
    bool IsMove();

    virtual void SetMotion(Motion _motion);
    virtual void SetMotion(GSuint _ID, bool _Loop);

    void Roll();
    bool IsRollEnd()const;

    float MotionEndTime(GSuint _motion);
    float MotionEndFrame(GSuint _motion);

    virtual float PowerRate()const;

    virtual const float ToFrame(const float _time)const;

    virtual void OnBrake();

    void PlaySE(GSuint _num)const;
    void PlaySE(GSuint _min, GSuint _max)const;
    void PlaySE()const;

protected:
    InputController& m_Input{ GameManager::GetInput() };
    static ActionManager* m_Manager;

    IWorld* m_World{ nullptr };
    Actor* m_Player{ nullptr };
    Motion* m_Motion{ nullptr };
    AnimatedMesh* m_Mesh{ nullptr };
    std::string m_Name{ "" };
    std::string m_Tag{ "PlayerAttackTag" };

    float m_Timer{ 0.0f };

    int m_GetCount{ 1 };

    const float m_RollTime{ 15.0f };

    bool m_IsBrake{ false };
};

#endif
