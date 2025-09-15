#include "Weapon.h"

#include"GameManager.h"
#include"World/World.h"
#include"Actor/Character/Player.h"
#include"Rendering/Effect.h"
#include<GSeffect.h>
#include"Rendering/Field.h"

GStransform* Weapon::m_Player{ nullptr };

void Weapon::start()
{
    const Player* p_{ (Player*)m_World->find_actor("Player").get() };
    if (p_ != nullptr && p_->IsGetAction(name()))m_IsDuplicate = true;

    //EffectID id_{ m_IsDuplicate ? Buff01EndlessRed : Buff01EndlessBlue };
    //m_Effect = Effect::Play(id_, transform().position());
}

void Weapon::update(float delta_time)
{
}

void Weapon::draw() const
{
    if (m_IsDraw) m_Mesh.draw();

#ifdef _DEBUG
    if (enable_collider_)collider().draw();
#endif
}

void Weapon::react(Actor& _other)
{
    if (_other.name() == "Player" && !IsGotten()) {
        m_State = State_Stay;
    }
    else if (_other.eachTag("EnemyTag") && IsGotten()) {
        _other.OnDamage(m_Damage, (*this));
        float time_{ m_Damage / _other.MaxLife() * 0.01f };
        GameManager::GetTime().HitStop(0.0f, time_);
    }
}

void Weapon::OnDamage(float _damage, Actor& _other)
{

}

const GSmatrix4& Weapon::HandLocalMatrix() const
{
    return m_HandLocalMatrix;
}

void Weapon::HandLoacalMatrix(const GSmatrix4& _mat)
{
    m_HandSubMatrix = _mat;
}

void Weapon::HandTranslate(const GSvector3& _pos)
{
    m_HandSubMatrix.setPosition(_pos);
}

void Weapon::HandTranslateY(const float& _pos)
{
    HandTranslate(GSvector3{ 0.0f,_pos,0.0f });
}

const GSvector3 Weapon::HandTranslate() const
{
    return m_HandSubMatrix.position();
}

void Weapon::ResetHandTransform()
{
    m_HandSubMatrix = GS_MATRIX4_IDENTITY;
}

void Weapon::Get(ActionManager* _aManager, AnimatedMesh* _playerMesh, Motion* _motion, const GSmatrix4* _hand, const GSmatrix4* _Back)
{
    SetAction(_aManager, _playerMesh, _motion);
    m_HandBone = _hand;
    m_BackBone = _Back;
    enable_collider_ = false;

    //gsStopEffect(m_Effect);
}

bool Weapon::IsGotten() const
{
    return m_State != State_Item ? true : false;
}

void Weapon::SetEnable(bool _enable)
{
    enable_collider_ = _enable;
}

void Weapon::OnAttack(float _damage)
{
    OnAttack(_damage, 0.0f, 8.0f);
}

void Weapon::OnAttack(float _damage, float _delay, float _time)
{
    m_State = State_Attack;
    SetEnable(true);
    m_Damage = _damage;

    m_Delay = _delay;
    m_Time = _time;
}

void Weapon::OnBack()
{
    m_State = State_Stay;
    SetEnable(false);

    m_Delay = 0.0f;
    m_Time = 0.0f;
}

void Weapon::SetDraw(bool flag_)
{
    m_IsDraw = flag_;
}

void Weapon::BaseUpdate(float delta_time)
{
    if (IsGotten()) {
        GSmatrix4 transform_{ GS_MATRIX4_IDENTITY };

        if (m_State == State_Stay && m_BackBone != nullptr) {
            transform_ *= m_BackLocalMatrix;
            transform_ *= *m_BackBone;
            transform_ *= m_Player->localToWorldMatrix();
        }
        else if (m_State == State_Attack && m_HandBone != nullptr) {
            // calc transform matrix            
            transform_ = m_HandSubMatrix;
            transform_ *= m_HandLocalMatrix;
            transform_ *= *m_HandBone;
            transform_ *= m_Player->localToWorldMatrix();
        }

        transform().position(transform_.position());
        transform().rotation(transform_.getQuaternion());

        float deltaTime{ delta_time / 60.0f };

        if (m_Delay <= 0.0f) {
            // true collider
            enable_collider_ = true;

            // dese
            if (m_Time <= 0.0f) {
                enable_collider_ = false;
            }
            // update life span
            m_Time -= deltaTime;
        }

        if (m_Delay > 0.0f)
            enable_collider_ = false;

        //	count down delay timer
        m_Delay -= deltaTime;
    }
    else {
        /*GSvector3 pos{ transform().position() };
        m_World->field()->SetHeight(&pos);*/
        //gsSetEffectPosition(m_Effect, &pos);
        m_BrakeTimer -= delta_time / 60.0f;

        if (m_BrakeTimer <= 0.0f)die();
    }

    m_Mesh.update(delta_time);
    m_Mesh.transform(transform().localToWorldMatrix());
}
