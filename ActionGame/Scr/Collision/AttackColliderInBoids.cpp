#include "AttackColliderInBoids.h"

#include"Actor/Boids/BoidsActor.h"

AttackColliderInBoids::AttackColliderInBoids(IWorld* _world, BoidsActor* _owner, const SeveralSphere& _collider, const std::string& _tag, const std::string& _name, float _lifespan, float _delay, float _damage)
{
    m_World = _world;
    tag_ = _tag;

    m_Owner = _owner;
    name_ = _name;

    collider_ = _collider;
    transform_.position(GSvector3::zero());

    m_LifeSpanTimer = _lifespan; m_DelayTamer = _delay;

    m_Damage = _damage;

    enable_collider_ = false;
}

void AttackColliderInBoids::update(float delta_time)
{
    if (m_Owner->is_dead())die();

    if (m_DelayTamer <= 0.0f) {
        // true collider
        enable_collider_ = true;

        // dese
        if (m_LifeSpanTimer <= 0.0f) {
            die();
        }
        // update life span
        m_LifeSpanTimer -= delta_time;
    }

    if (m_DelayTamer > 0.0f)
        enable_collider_ = false;
}

void AttackColliderInBoids::draw() const
{
#ifdef _DEBUG
    if (enable_collider_)collider().draw();
#endif
}

void AttackColliderInBoids::react(Actor& other)
{
    if (!is_dead() && (m_Owner == nullptr || m_Owner == &other)) {
        return;
    }
    else if (m_Owner->GetParent() != nullptr) {
        if (!m_Owner->GetParent()->IsInBoids(&other)) {
            other.OnDamageA(other);
            die();
        }
    }
    else {
        other.OnDamageA(other);
        die();
    }
}
