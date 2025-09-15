#include "Goal.h"

#include<GSeffect.h>
#include<Tween/Tween.h>
#include"Assets.h"
#include"World/World.h"

#include"Collision/Line.h"

Goal::Goal(IWorld* world, const GSvector3 _pos, float _spawanTime, float _isGoalTime)
{
    m_World = world;
    name_ = "Goal";
    tag_ = "GoalTag";

    transform().position(_pos);

    m_Mesh = { Mesh_Goal };

    m_Mesh.transform(transform().localToWorldMatrix());
    collider_ = Sphere{ 1.0f };

    m_EnableTime = _spawanTime;
    m_IsEnable = false;

    m_IsGoalTime = _isGoalTime;
    m_IsCanGoal = false;
}

Goal::~Goal()
{
    gsStopEffect(m_BuffEffect);
}

void Goal::start()
{
    M_Player = m_World->find_actor("Player");
}

void Goal::update(float delta_time)
{
    if (M_Player == nullptr)return;

    m_Timer += delta_time / 60.0f;

    if (!m_IsEnable && m_EnableTime <= m_Timer) {
        m_IsEnable = true;
    }
    else if (m_IsEnable && !m_IsCanGoal && m_IsGoalTime <= m_Timer) {
        m_IsCanGoal = true;

        GSvector3 pos{ transform().position() }, scale{ GSvector3::one() * 2.0f };
        GSmatrix4 mat{ GSmatrix4::TRS(pos,GSquaternion::identity(),scale) };
        m_BuffEffect = gsPlayEffectEx(MagicCircle, &mat);
        gsSetEffectAutoDrawing(m_BuffEffect, false);
        Tween::Value(0.0f, 1.0f, 30.0f * 60.0f, [=](float val) {
            GScolor _color{ 1.0f,1.0f,1.0f,val };
            gsSetEffectColor(m_BuffEffect, &_color); }
        );
    }

    if (m_IsCanGoal && collider().intersects(M_Player->collider())) {
        m_IsOnPlayer = true;
    }
    else
    {
        m_IsOnPlayer = false;
    }

    if (m_IsOnPlayer && m_Input.GetTrigger(GS_XBOX_PAD_A))m_GameManager->ChangeScene("ResultScene");
}

void Goal::draw() const
{
    if (m_IsEnable)m_Mesh.draw();
}

void Goal::draw_gui() const
{
    if (m_IsOnPlayer) {
        GSvector3 pos_{ transform().position() };
        pos_.y += 1.0f;
        const auto tex_{ gsGetTexture(ButtonA) };
        if (tex_ == nullptr)return;
        GSrect rec_{ 1.0f,1.0f,-1.0f,-1.0f };
        gsDrawSprite3D(ButtonA, &pos_, &rec_, NULL, NULL, NULL, 0);
    }

    if (m_IsCanGoal) {
        gsBeginRenderingEffect(); {
            gsDrawEffectEx(m_BuffEffect);
        }gsEndRenderingEffect();
    }
}

void Goal::react(Actor& _other)
{
}
