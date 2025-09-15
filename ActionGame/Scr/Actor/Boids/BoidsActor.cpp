#include "BoidsActor.h"

#include<GameManager.h>

#include"World/World.h"
#include"BoidsManager.h"
#include"Assets.h"

void BoidsActor::draw() const
{
    if (m_IsInScreen) m_Mesh.drawInstancing(ShaderInstancing);

#ifdef _DEBUG
    if (enable_collider_)collider().drawEx();
#endif
}

void BoidsActor::end()
{
    if (m_Parent != nullptr)m_Parent->Delete(this);
}

void BoidsActor::OnDamage(float _damage, Actor& _other)
{
    m_Life -= _damage;
    ChangeState(Damage, { 0,false });
}

bool BoidsActor::IsInGroup() const
{
    if (m_Parent != nullptr)return true;
    else return false;
}

bool BoidsActor::IsInGroup(const Actor* _actor) const
{
    if (m_Parent == nullptr || _actor == nullptr)return false;
    else return m_Parent->IsInBoids(_actor);
}

BoidsController* BoidsActor::GetParent() const
{
    return m_Parent;
}

void BoidsActor::OnParent(std::function<void()> _function)
{
    if (m_Parent == nullptr)return;

    _function();
}

void BoidsActor::SetBoidVector(const GSvector3& _vec)
{
    m_BoidVector = _vec;
}

GSvector3 BoidsActor::BoidVector(const GSvector3& _vec)
{
    if (m_Parent != nullptr)return _vec + m_BoidVector;
    else return m_BoidVector = _vec;
}

bool BoidsActor::IsOverMove()
{
    return m_State == Move ? true : false;
}

void BoidsActor::InGroups(BoidsController* _parent)
{
    if (m_Parent != nullptr)m_Parent->Delete(this);
    m_Parent = _parent;
    m_State = Move;
}

void BoidsActor::OutGroups()
{
    m_Parent = nullptr;
}

void BoidsActor::ChangeState(State _state, Motion _motion)
{
    if (_state == Move || _state == Attack)
        enable_collider_ = true;

    m_State = _state;
    m_StateTimer = 0.0f;
    ChangeMotion(_motion);
}

BoidsActor::State BoidsActor::GetState() const
{
    return m_State;
}

void BoidsActor::OnAttack(Actor* _other)
{
    if (m_State == Attack)return;
    m_AttackTarget = _other->ptr();
}

Actor* BoidsActor::AttackTarget() const
{
    return m_AttackTarget.lock().get();
}

bool BoidsActor::IsTogehter() const
{
    return m_IsTogether;
}

void BoidsActor::SetTogether(bool _flag)
{
    m_IsTogether = _flag;
}

void BoidsActor::ChangeMotion(Motion _motion)
{
    m_Motion = _motion;
}

void BoidsActor::ChangeMotion(GSuint _motion, bool _loop)
{
    ChangeMotion({ _motion,_loop });
}

BoidsActor::BoidParamater BoidsActor::GetBoidParam() const
{
    return m_Param;
}

GSvector3& BoidsActor::Velocity()
{
    return m_Velocity;
}

void BoidsActor::Initialize()
{
    tag_ = "EnemyTag";
    m_SubTag = { "BoidsEnemyTag" };

    m_State = Move;
}

void BoidsActor::BoidUpdate(float delat_time)
{
    m_Mesh.Instancing()->color = IsInGroup() ? GetParent()->GetGroupColor() : GScolor{ 1.0f,1.0f,1.0f,1.0f };
}

void BoidsActor::BoidReact(Actor& _other, int _num, GSvector3 _center)
{
    if (_other.eachTag("BoidsEnemyTag")) {
        BoidsManager& m_{ (BoidsManager&)(*m_World->find_actor("BoidsManager").get()) };
        BoidsActor& other_{ (BoidsActor&)_other };

        if (!IsInGroup()) {
            if (!other_.IsInGroup())m_.CreateBoid(this);
            else other_.GetParent()->Add(this);
        }
        else if (other_.GetParent() != nullptr && other_.GetParent() != GetParent()) {
            if (!GetParent()->Add(other_.GetParent())) {
                OnAttack(&other_);
            }
        }
    }

    //  Distance
    if (!IsLength(0) && IsOverMove()) {
        const GStransform& t_{ transform() };
        const Sphere& s_{ collider_.Get(_num) };
        GSvector3 center_{ _center };

        center_ -= t_.position();
        center_ += -t_.right() * s_.center.x;
        center_ += -t_.forward() * s_.center.z;
        center_ += -t_.up() * s_.center.y;
        const float deltaTime{ GameManager::GetTime().DeltaTime() * 0.5f };
        GSvector3 pos_ = transform().position() + center_.normalized() * deltaTime;

        transform().position(pos_);
    }
}
