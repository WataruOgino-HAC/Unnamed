#include "Spear.h"

#include<imgui/imgui.h>
#include"Actor/Character/PlayerAnimation.h"
#include"Tween/Tween.h"
#include"World/World.h"
#include"Rendering/Field.h"
#include"Rendering/Effect.h"
#include"TimeManager.h"

Spear::Spear(IWorld* _world, Weapon* _weapon, Motion* _motion, AnimatedMesh* _mesh)
{
    m_World = _world;
    m_Spear = _weapon;
    m_Motion = _motion;
    m_Mesh = _mesh;
    m_Name = "Spear";

    m_Player = m_World->find_actor("Player").get();
    m_Transform = &m_Player->transform();
}

void Spear::Start()
{
    m_Mesh->add_event(0, MotionSpear_01, 1, [=] {
        Tween::Value(m_Spear->HandTranslate().y, 0.0f, 15, [=](float val) {
            m_Spear->HandTranslateY(val); }
        ); }, m_Name
    );
    m_Mesh->add_event(0, MotionSpear_01, 15, [=] {
        const GSvector3 pos{ 0.0f,1.0f,0.0f }, rot{ 0.0f,0.0f,180.0f };
        Effect::Play(Slash03, &m_Player->transform(), pos, rot);
        PlaySE(); }, m_Name
    );
    m_Mesh->add_event(0, MotionSpear_03, 22.5f, [=] {
        const GSvector3 pos{ 0.0f,1.0f,1.0f }, rot{ 0.0f,0.0f,0.0f };
        Effect::Play(Slash02white, &m_Player->transform(), pos, rot);
        PlaySE(); }, m_Name
    );
    m_Mesh->add_event(0, MotionSpear_04, 10, [=] {
        Tween::Value(m_Spear->HandTranslate().y, 0.7f, 30, [=](float _val) {
            m_Spear->HandTranslateY(_val); }
        ).OnComplete([=] {
            Tween::Value(m_Spear->HandTranslate().y, 0.0f, 15.0f, [=](float _val) {
                m_Spear->HandTranslateY(_val); }
            ).Delay(8.f); }
        ); }, m_Name
    );
    m_Mesh->add_event(0, MotionSpear_04, 35, [=] {
        const GSvector3 pos{ 0.0f,1.0f,1.7f }, rot{ -25.0f,0.0f,90.0f };
        Effect::Play(Slash02white, &m_Player->transform(), pos, rot);
        PlaySE(); }, m_Name
    );
    m_Mesh->add_event(0, MotionSpear_04, 37.5, [=] {
        GSvector3 pos_{ m_Spear->collider(0).center };
        m_World->field()->SetHeight(&pos_);
        Effect::Play(GroundShock, pos_);}, m_Name
    );
}

void Spear::Update(float delta_time)
{
    if (m_Spear == nullptr || !m_Spear->IsGotten())return;

    m_Timer += delta_time;

    const GSuint motion_{ m_Motion->ID - MotionSpear_01 };

    if (IsAction()) {
        if (m_Mesh->motion_end_time() - 15.0f <= m_Timer) {
            IsAction(false);
        }
        else if (IsRollEnd() || m_Mesh->motion_end_time() - 40.0f <= m_Timer) {
            m_MotionVec = m_Input.GetVector(m_World);

            if (m_Input.State(InputController::X) && m_Spear->IsGotten()) {
                const GSuint next{ ((motion_ + 1) % 4) + MotionSpear_01 };

                SetMotion(next, false);
                m_Spear->OnAttack(Damage(motion_) * m_GetCount, 0.0f, MotionEndTime(next) - 0.3f);
            }
            else if (m_Input.State(InputController::B)) {
                Roll();
            }
        }
        else if (m_MotionVec.length() > 0.0f) {
            GSquaternion roto{ GSquaternion::lookRotation(m_MotionVec) };
            roto = GSquaternion::slerpUnclamped(m_Transform->rotation(), roto, 0.05f * delta_time);
            m_Transform->rotation(roto);
        }
    }
    else {
        if (m_Input.Trigger(InputController::X)) {
            SetMotion(MotionSpear_01, false);
            m_Spear->OnAttack(m_Damage[0] * m_GetCount, 0.0f, MotionEndTime(MotionSpear_01) - 0.3f);
            IsAction(true);
        }
        else if (m_Motion->ID == MotionSpear_Idle && m_Timer >= 60.0f) {
            Reset();
        }
        else if (IsMove() && m_Mesh->motion_end_time() >= m_Timer) {
            SetMotion(MotionSpear_Idle, true);
        }

    }
}

void Spear::Reset()
{
    m_Timer = 0.0f;
    m_Spear->OnBack();
    IsMove(false);
}

void Spear::Open()
{
    m_Spear->SetDraw(true);
}

void Spear::Close()
{
    m_Spear->SetDraw(false);
    m_Spear->ResetHandTransform();
}

void Spear::OnBrake()
{
    m_Mesh->delete_event(m_Name);
    m_Spear->die();
    m_IsBrake = true;
}

float Spear::Damage(unsigned int _motion) const
{
    _motion = CLAMP(_motion, 0, m_Damage.size() - 1);
    return m_Damage[_motion];
}
