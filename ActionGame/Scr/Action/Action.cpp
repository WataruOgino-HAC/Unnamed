#include "Action.h"

#include"Actor/Character/PlayerAnimation.h"
#include"Tween/Tween.h"

#include"World/World.h"
#include"Actor/Character/Player.h"
#include"ActionManager.h"
#include"Assets.h"

ActionManager* Action::m_Manager{ nullptr };

void Action::Manager(ActionManager* _manager)
{
    m_Manager = _manager;
}

ActionManager* Action::Manager() const
{
    return m_Manager;
}

bool Action::IsAction(bool _flag)
{
    if (Manager() != nullptr)Manager()->IsAction(_flag);
    if (_flag)IsMove(_flag);
    return _flag;
}

void Action::Start()
{
}

void Action::Update(float delta_time)
{
}

std::string Action::Name()const
{
    return m_Name;
}

void Action::Reset()
{
    m_Timer = 0.0f;
}

bool Action::IsAction()
{
    if (Manager() != nullptr)
        return Manager()->IsAction();
    else
        return false;
}

bool Action::IsMove(bool _flag)
{
    if (Manager() != nullptr)Manager()->IsMove(_flag);

    return _flag;
}

bool Action::IsMove()
{
    if (Manager() != nullptr)
        return Manager()->IsMove();
    else
        return false;
}

int Action::GetCount() const
{
    return m_GetCount;
}

void Action::PowerUP()
{
    m_GetCount += 1;
}

void Action::PowerDown()
{
    m_GetCount -= 1;

    if (m_GetCount == 0) {
        OnBrake();
    }
}

bool Action::IsBrake() const
{
    return m_IsBrake;
}

void Action::SetMotion(Motion _motion)
{
    m_Motion->ID = _motion.ID;
    m_Motion->Loop = _motion.Loop;
    m_Timer = 0.0f;
}

void Action::SetMotion(GSuint _ID, bool _Loop)
{
    SetMotion({ _ID,_Loop });
}

void Action::Roll()
{
    if (m_World == nullptr || m_Player == nullptr || m_Motion->ID == MotionRoll)return;

    SetMotion(MotionRoll, false);

    const GStransform& t_{ m_Player->transform() };
    GSvector3 vec_{ m_Input.GetVector(m_World) };
    if (vec_.length() == 0.0f)vec_ = -t_.forward();
    GSvector3 pos_{ t_.position() + vec_ * 3.0f };

    Tween::Vector3(t_.position(), pos_, m_RollTime, [=](GSvector3 _pos) {
        _pos.y = m_Player->transform().position().y;
        m_Player->transform().position(_pos); }
    );
    m_Player->transform().rotation(GSquaternion::lookRotation(-vec_));
}

bool Action::IsRollEnd() const
{
    if (m_Motion == nullptr)return false;
    return m_Motion->ID == MotionRoll && m_Timer > m_RollTime;
}

float Action::MotionEndTime(GSuint _motion)
{
    return MotionEndFrame(_motion) / 60.0f;
}

float Action::MotionEndFrame(GSuint _motion)
{
    if (m_Mesh == nullptr)return 0.0f;
    else return m_Mesh->motion_end_time(_motion, 0);
}

float Action::PowerRate() const
{
    return 1 + ((m_GetCount - 1) * 0.5f);
}

const float Action::ToFrame(const float _time) const
{
    return _time * 60.0f;
}

void Action::OnBrake()
{
    m_IsBrake = true;
}

void Action::PlaySE(GSuint _num)const
{
    GSuint seID{ (Swing01 - 1) + _num };
    gsPlaySE(seID);
}

void Action::PlaySE(GSuint _min, GSuint _max)const
{
    PlaySE(gsRand(_min, _max));
}

void Action::PlaySE() const
{
    PlaySE(1, 9);
}
