#include "AttackCollider.h"

#include<imgui/imgui.h>
#include"GameManager.h"

AttackCollider::AttackCollider(IWorld* world, const GStransform _owner, const SeveralSphere& collider,
    const std::string& tag, const std::string& name, const std::string& owner_tag,
    float lifespan, float delay, float _damage)
    :lifespan_timer_{ lifespan }, delay_timer_{ delay }
{
    m_World = world;
    tag_ = tag;
    owner_tag_ = owner_tag;
    name_ = name;

    collider_ = collider;
    transform_.position(_owner.position());

    lifespan_timer_ = lifespan; delay_timer_ = delay;

    m_Damage = _damage;

    enable_collider_ = false;
}

AttackCollider::AttackCollider(IWorld* world, const SeveralSphere& collider,
    const std::string& tag, const std::string& name, const std::string& owner_tag,
    float lifespan, float delay, float _damage)
{
    m_World = world;
    tag_ = tag;
    owner_tag_ = owner_tag;
    name_ = name;

    collider_ = collider;
    transform_.position(GSvector3::zero());

    lifespan_timer_ = lifespan; delay_timer_ = delay;

    m_Damage = _damage;

    enable_collider_ = false;
}

void AttackCollider::update(float delta_time)
{
    if (delay_timer_ <= 0.0f) {
        // true collider
        enable_collider_ = true;

        if (lifespan_timer_ <= 0.0f) {
            die();
        }
        // update life span
        lifespan_timer_ -= delta_time;
    }
    else {
        delay_timer_ -= delta_time;
    }

    if (delay_timer_ > 0.0f)
        enable_collider_ = false;
}

void AttackCollider::draw() const
{
#ifdef _DEBUG
    if (enable_collider_)collider().draw();
#endif
}

void AttackCollider::react(Actor& other)
{
    if (other.tag() == tag() || other.tag() == owner_tag_)return;

    other.OnDamage(m_Damage, *this);
    if (other.eachTag("EnemyTag") && tag() == "PlayerAttackTag") {
        float time_{ (m_Damage / other.MaxLife()) * 0.05f };
        GameManager::GetTime().HitStop(0.25f, time_);
    }

    //enable_collider_ = false;
}

Sphere& AttackCollider::GetCollider(int _num)
{
    if (_num > collider_.Get().size())_num = 0;
    return collider_.Get(_num);
}

Actor* AttackCollider::GetReactActor() const
{
    return nullptr;
}
