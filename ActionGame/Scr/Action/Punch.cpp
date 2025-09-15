#include "Punch.h"

#include<imgui/imgui.h>
#include<vector>
#include<functional>

#include"World/World.h"
#include"Actor/Actor.h"
#include"Actor/Character/PlayerAnimation.h"
#include"Collision/AttackBoneCollider.h"

Punch::Punch(IWorld* _world, Motion* _motion, AnimatedMesh* _mesh)
{
    m_World = _world;
    m_Motion = _motion;
    m_Mesh = _mesh;
    m_Name = "Punch";
}

void Punch::Start()
{
    m_Player = m_World->find_actor("Player").get();
}

void Punch::Update(float delta_time)
{
    m_Timer += delta_time;

    const GSuint motion_{ m_Motion->ID - MotionPunchL1 };

    if (IsAction()) {
        // calc rotation vector
        GSvector3 look_{ m_Input.GetVector(m_World) };

        if (m_Mesh->motion_end_time() <= m_Timer) {
            SetMotion(MotionIdle, true);
            IsAction(false);
            Reset();
        }
        else if (m_Mesh->motion_end_time() - ToFrame(ReserveTime(motion_)) <= m_Timer) {

            if (m_Input.State(InputController::X)) {
                const GSuint next_{ (motion_ + 1) % M_ComboCount };

                SetMotion(next_ + MotionPunchL1, false);
                OnAttackCollider(next_);
            }
            else if (m_Input.State(InputController::B)) {
                Roll();
            }
        }

        if (look_.length() > 0.0f) {
            GSquaternion roto{ GSquaternion::lookRotation(look_.normalized()) };

            // get player rotation
            GSquaternion playerRot_{ m_Player->transform().rotation() };

            //  rotation
            roto = GSquaternion::slerpUnclamped(playerRot_, roto, 0.01f * delta_time);
            m_Player->transform().rotation(roto);
        }
    }
    else {
        if (m_Input.State(InputController::X)) {
            if (m_Motion->ID == MotionRun || m_Motion->ID == MotionBoost) {
                SetMotion(MotionPunchDA, false);
                OnAttackCollider(1, MotionPunchDA);
            }
            else {
                SetMotion(MotionPunchL1, false);
                OnAttackCollider(0);
            }

            IsAction(true);
        }
    }
}

void Punch::Reset()
{
    IsMove(false);
    m_Timer = 0.0f;
}

void Punch::OnAttackCollider(const int _localMotion)
{
    vector<vector<int>>boneNum_{
        {8,7,8,9},
      {29,28,29,30}
    };
    const float damage_{ 2.0f };

    m_World->add_actor(new AttackBoneCollider{
        m_World,&m_Player->transform(),
        {0.5f,0.2f,0.2f,0.2f},m_Mesh,boneNum_[_localMotion % 2],
        m_Name,m_Tag,m_Player->tag(),{""},
        gsRandf(damage_ - 1.0f,damage_), 0.2f,
        m_Mesh->motion_end_time(_localMotion + MotionPunchL1,0) / 60.0f - 0.2f
        });
}

void Punch::OnAttackCollider(const int _localMotion, const int _motion)
{
    vector<vector<int>>boneNum_{
        {8,7,8,9},
      {29,28,29,30}
    };
    float damage_{ 2.0f };

    m_World->add_actor(new AttackBoneCollider{
    m_World,&m_Player->transform(),
    {0.5f,0.2f,0.2f,0.2f},m_Mesh,boneNum_[_localMotion % 2],
    m_Name,m_Tag,m_Player->tag(),{""},
    gsRandf(damage_ - 1.0f,damage_ + 1.0f), 0.2f,
    m_Mesh->motion_end_time(_motion,0) / 60.0f - 0.2f
        });
}

float Punch::ReserveTime(int _motionNum) const
{
    if (_motionNum < m_ReserveTime.size())
        return m_ReserveTime[_motionNum];
    else
        return 0.5f;
}
