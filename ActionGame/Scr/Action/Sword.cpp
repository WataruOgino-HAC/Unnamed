#include "Sword.h"

#include"World/World.h"
#include"Actor/Character/PlayerAnimation.h"

#include<imgui/imgui.h>
#include"Rendering/Effect.h"
#include"Collision/AttackBoneCollider.h"

const int C_FirstMotion[]{ MotionSword1_01,MotionSword2_01 };

Sword::Sword(IWorld* _world, Weapon* _weapon, Motion* _motion, AnimatedMesh* _mesh)
{
    m_World = _world;
    m_Sword = _weapon;
    m_Motion = _motion;
    m_Mesh = _mesh;
    m_Name = "Sword";

    m_Player = m_World->find_actor("Player").get();
    m_Transform = &m_Player->transform();
}

void Sword::Start()
{
    /*  Effect  */ {
        m_Mesh->add_event(0, MotionSword1_01, ToFrame(0.5f), [=] {
            const GSvector3
                pos{ 0.0f,1.0f,0.0f },
                rot{ 0.0f,0.0f,168.320f };
            Effect::Play(Slash2Red, m_Transform, pos, rot, 1.0f);
            PlaySE();
            }, m_Name
        );
        m_Mesh->add_event(0, MotionSword1_02, 35, [=] {
            const GSvector3
                pos{ 0.0f,0.710f,0.570f },
                rot{ 0.0f,0.0f,-3.770f };
            Effect::Play(Slash2Red, m_Transform, pos, rot, 1.0f);
            PlaySE();
            }, m_Name
        );
        m_Mesh->add_event(0, MotionSword1_03, 40, [=] {
            const GSvector3
                pos{ 0.0f,1.0f,0.0f },
                rot{ -63.0f,10.530f,-106.470f };
            Effect::Play(Slash2Red, m_Transform, pos, rot, 1.0f);
            PlaySE();
            }, m_Name
        );
        m_Mesh->add_event(0, MotionSword1_04, 35, [=] {
            const GSvector3
                pos{ 0.0f,1.0f,0.470f },
                rot{ -39.790f,0.0f,90.0f };
            Effect::Play(Slash2Red, m_Transform, pos, rot, 1.0f);
            PlaySE();
            }, m_Name
        );
        m_Mesh->add_event(0, MotionSword2_02, 10, [=] {
            const GSvector3
                pos{ 0.0f,1.0f,0.0f },
                rot{ -27.0f,0.0f,121.730f };
            Effect::Play(Slash2Red, m_Transform, pos, rot, 1.0f);
            PlaySE();
            }, m_Name
        );
        m_Mesh->add_event(0, MotionSword2_03, 5, [=] {
            const GSvector3
                pos{ 0.0f,1.0f,0.0f },
                rot{ -38.0,0.0f,-54.0 };
            Effect::Play(Slash2Red, m_Transform, pos, rot, 1.0f);
            PlaySE();
            }, m_Name
        );
        m_Mesh->add_event(0, MotionSword2_04, 17.5, [=] {
            const GSvector3
                pos{ 0.0f,1.0f,0.360f },
                rot{ -31.860f,0.0f,90.0f };

            PlaySE();          Effect::Play(Slash2Red, m_Transform, pos, rot, 1.0f);
            }, m_Name
        );
        m_Mesh->add_event(0, MotionSwordDA, 22.5, [=] {
            const GSvector3
                pos{ 0.0f,1.0f,0.520f },
                rot{ -32.0f,0.0f,46.0f };
            Effect::Play(Slash2Red, m_Transform, pos, rot, 1.0f);
            PlaySE();
            }, m_Name
        );
    }
}

void Sword::Update(float delta_time)
{
    m_Timer += delta_time;

    const GSuint motion_{ m_Motion->ID - C_FirstMotion[m_Mode] };

    if (IsAction()) {
        // befor motion
        if (m_Mesh->motion_end_time() - 15.0f <= m_Timer) {
            IsAction(false);
        }
        else if (IsRollEnd() || m_Mesh->motion_end_time() - InputFlame(motion_) <= m_Timer) {
            //  Player rotation
            m_MotionVec = m_Input.GetVector(m_World);

            if (m_Input.State(InputController::X) && m_Sword->IsGotten()) {
                const GSuint
                    Next_{ ((motion_ + 1) % MotionCount()) },
                    nextMotion_{ Next_ + C_FirstMotion[m_Mode] };

                SetMotion(nextMotion_, false);
                SetAttack(Next_);
            }
            else if (m_Input.State(InputController::B)) {
                Roll();
            }
        }
        //  playing motion
        else if (m_MotionVec.length() > 0.0f && m_Motion->ID != MotionRoll) {
            GSquaternion roto{ GSquaternion::lookRotation(m_MotionVec) };
            roto = GSquaternion::slerpUnclamped(m_Transform->rotation(), roto, 0.05f * delta_time);
            m_Transform->rotation(roto);
        }
    }
    else {
        if (m_Input.Trigger(InputController::X)) {
            GSuint motion_{ 0 };
            const GSvector3 axis{ m_Input.GetVector(m_World) };
            if (axis.length() > 0.0f || (m_Mode == Greate && IsMove())) {
                GSquaternion rot_{ m_Transform->rotation() };
                if (axis.length() > 0.0f)rot_ = GSquaternion::lookRotation(axis);
                m_Transform->rotation(rot_);

                m_Mode = Greate;
                motion_ = MotionSwordDA;
            }
            else {
                m_Mode = Normal;
                motion_ = MotionSword1_01;
            }

            SetAttack(motion_ - C_FirstMotion[m_Mode]);
            SetMotion(motion_, false);
            IsAction(true);
        }
        else if (IsIdle() && m_Timer >= 60.0f) {
            Reset();
        }
        else if (IsMove() && m_Mesh->motion_end_time() <= m_Timer) {
            SetMotion(C_FirstMotion[m_Mode] - 1, true);
        }
    }
}

void Sword::Reset()
{
    m_Sword->OnBack();
    m_Timer = 0.0f;
    IsMove(false);
}

void Sword::Open()
{
    m_Sword->SetDraw(true);
}

void Sword::Close()
{
    m_Sword->SetDraw(false);
}

const int Sword::MotionCount(Mode _mode) const
{
    return M_MotionCount[_mode];
}

const int Sword::MotionCount() const
{
    return M_MotionCount[m_Mode];
}

const float Sword::Damage(int _motion) const
{
    return m_Damages[m_Mode][_motion];
}

void Sword::SetAttack(int _motion)
{
    const float delay_{ m_AttackDelay[m_Mode][_motion] };
    const int motion_{ _motion + C_FirstMotion[m_Mode] };
    const float lerp_{ 0.25f };

    if (!(m_Mode == Greate && _motion == 0)) {
        m_Sword->OnAttack(
            Damage(_motion) * PowerRate(), delay_,
            MotionEndTime(motion_) - delay_ - lerp_
        );
    }
    else {
        m_World->add_actor(new AttackBoneCollider
            { m_World,m_Transform,
            {0.8f},m_Mesh,{2},
            "PlayerAttack","PlayerAttackTag","PlayerTag",{""},
            Damage(_motion) * PowerRate(),delay_,
            MotionEndTime(motion_) - delay_ - lerp_ }
        );
    }
}

const float Sword::InputFlame(unsigned int _motion) const
{
    return (_motion < m_InputFlame[m_Mode].size()) ? m_InputFlame[m_Mode][_motion] : 0.0f;
}

bool Sword::IsIdle() const
{
    if (m_Motion->ID == MotionSword1_Idle || m_Motion->ID == MotionSword2_Idle)
        return true;
    else
        return false;
}

void Sword::OnBrake()
{
    m_Mesh->delete_event(m_Name);
    m_Sword->die();
    m_IsBrake = true;
}
