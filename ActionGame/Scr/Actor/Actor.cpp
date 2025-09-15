#include "Actor.h"

#include<functional>

#include"TimeManager.h"

pActor Actor::ptr()
{
    return shared_from_this();
}

std::shared_ptr<const Actor> Actor::ptr() const
{
    return shared_from_this();
}

void Actor::load()
{
}

void Actor::start()
{
}

void Actor::update(float delta_time)
{
}

void Actor::late_update(float delta_time)
{
}

void Actor::draw() const
{
}

void Actor::draw_shadow_map() const
{
    draw();
}

void Actor::draw_transparent() const
{
}

void Actor::late_draw() const
{
}

void Actor::draw_gui() const
{
}

void Actor::end()
{
}

bool Actor::is_enable()
{
    return enable_collider_;
}

void Actor::is_enable(bool _flag)
{
    enable_collider_ = _flag;
}

void Actor::react(Actor& other)
{
}

void Actor::react(Actor& other, int num_, GSvector3 center)
{
    react(other);
}

void Actor::handle_message(const std::string& message, void* param)
{
}

void Actor::collide(Actor& other)
{
    if (enable_collider_ && other.enable_collider_) {
        int n; int o; GSvector3 c;
        if (is_collide(other, &n, &o, &c)) {
            react(other, n, c);
            other.react(*this, o, c);
        }
    }
}

void Actor::die()
{
    dead_ = true;
}

bool Actor::is_collide(const Actor& other) const
{
    return is_collide(other, nullptr);
}

bool Actor::is_collide(const Actor& other, GSvector3* _center) const
{
    return is_collide(other, nullptr, _center);
}

bool Actor::is_collide(const Actor& other, int* _colliderNum, GSvector3* _center) const
{
    return  collider().intersects(other.collider(), _colliderNum, _center);
}

bool Actor::is_collide(const Actor& other, int* _colliderNum, int* _otherNum, GSvector3* _center) const
{
    return  collider().intersects(other.collider(), _colliderNum, _otherNum, _center);
}

bool Actor::is_dead() const
{
    return dead_;
}

const std::string& Actor::name() const
{
    return name_;
}

const std::string& Actor::tag() const
{
    return tag_;
}

const std::vector<std::string>& Actor::tags() const
{
    return m_SubTag;
}

const std::string Actor::tag(int _num) const
{
    return (_num < m_SubTag.size() && _num >= 0) ? m_SubTag[_num] : "";
}

const bool Actor::eachTag(std::string _tag) const
{
    if (tag() == _tag)return true;
    else {
        for (const auto& t_ : tags())
            if (t_ == _tag)return true;
        return false;
    }
}

const GStransform& Actor::transform() const
{
    return transform_;
}

GStransform& Actor::transform()
{
    return transform_;
}

GSvector3 Actor::velocity() const
{
    return m_Velocity;
}

SeveralSphere Actor::collider() const
{
    return collider_.transform(transform_.localToWorldMatrix());
}

SeveralSphere& Actor::GetCollider()
{
    return collider_;
}

BoundingSphere Actor::collider(int i) const
{
    return collider_.Get(i).transform(transform_.localToWorldMatrix());
}

const float& Actor::GetLife() const
{
    return m_Life;
}

const float& Actor::MaxLife() const
{
    return m_MaxLife;
}

void Actor::OnDamageF(float _damage)
{
    m_Life -= _damage;
}

void Actor::OnDamageA(Actor& _other)
{
    OnDamage(_other.Damage(), _other);
}

void Actor::OnDamage(float _damage, Actor& _other)
{
    m_Life -= _damage;
}

void Actor::OnHeal(float _AddLife)
{
    m_Life += _AddLife;
}

float Actor::Damage() const
{
    return m_Damage;
}

void Actor::GravityUpdate(float delta_time)
{
    float deltaTime{ delta_time / 60.0f };
    GSvector3 pos_{ transform().position() };

    m_Gravity += (M_MaxGravity / M_GravityTime) * deltaTime;
    m_Gravity = CLAMP(m_Gravity, 0.0f, M_MaxGravity);

    pos_.y -= m_Gravity * deltaTime;

    if (pos_.y <= -64.0f)die();

    transform().position(pos_);
}
