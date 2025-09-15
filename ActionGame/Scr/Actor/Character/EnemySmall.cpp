#include "EnemySmall.h"

#include<Rendering/Effect.h>
#include"GSeffect.h"

#include"Assets.h"

#include"Collision/Line.h"
#include"World/World.h"
#include"Rendering/Field.h"
#include"Actor/Boids/BoidsManager.h"
#include"Collision/AttackColliderInBoids.h"
#include"Tween/Tween.h"

#include<imgui/imgui.h>

std::weak_ptr<Actor> EnemySmall::m_Player;

EnemySmall::EnemySmall(IWorld* _world, const GSvector3 _position, GSuint _bufferId, const float _scale) :
    EnemySmall{ _world,_position,_bufferId,_scale,0.0f }
{
}

EnemySmall::EnemySmall(IWorld* _world, const GSvector3 _position, GSuint _bufferId, const float _scale, const float _rotation)
{
    m_World = _world;
    name_ = "SmallEnemy";
    enable_collider_ = true;

    m_Mesh = AnimatedMesh{ Mesh_EnemySmall };
    m_Mesh.Buffer()->bufferID = _bufferId;

    transform().position(_position);
    transform().localScale(GSvector3::one() * 0.8f);
    transform().rotation(GSquaternion::euler(0.0f, _rotation, 0.0f));

    m_Life *= _scale;
    m_AttackPower *= _scale;

    Initialize();
}

void EnemySmall::start()
{
    m_MaxLife = m_Life;
    m_Player = m_World->find_actor("Player");

    collider_ = BoundingSphere{ 0.75f,{0.0f,1.0f,0.0f} };
    collider_ += BoundingSphere{ 0.3f,{0.0f,1.4f,0.0f} };
    collider_ += BoundingSphere{ 0.3f,{0.0f,1.4f,0.0f} };
    collider_ += BoundingSphere{ 0.3f,{0.0f,1.4f,0.0f} };
}

void EnemySmall::update(float delta_time)
{
    EnemyUpdate(delta_time);
    BoidUpdate(delta_time);

    if (!m_IsLanding)GravityUpdate(delta_time);
    FieldCollider();

    if (m_Life <= 0.0f && !(m_State == Damage || m_State == Dead))
        ChangeState(Damage, { Motion_Damage,false });

    StateUpdate(delta_time);

    if (m_IsInScreen) {
        m_Mesh.change_motion(m_Motion);
        if (m_IsAnimated) m_Mesh.update(delta_time);
        m_Mesh.apply_root_motion(transform_);
        m_Mesh.transform(transform().localToWorldMatrix());
    }

    const auto& ms_{ m_Mesh.bone_matrices() };
    collider_.Get(1).center = ms_[0].position() + GSvector3{ 0.0f,0.25f,0.0f };
    collider_.Get(2).center = ms_[1].position();
    collider_.Get(3).center = ms_[27].position();
}

void EnemySmall::react(Actor& other, int _num, GSvector3 _center)
{
    BoidReact((BoidsActor&)other, _num, _center);
}

void EnemySmall::OnDamage(float _damage, Actor& _other)
{
    if (!enable_collider_)return;

    m_Life -= _damage;
    ChangeState(Damage, { Motion_Damage, false });
    enable_collider_ = false;

    m_AttackTarget = _other.ptr();
    m_IsTogether = true;

    if (_other.eachTag("PlayerAttackTag")) {
        if ((_damage / MaxLife()) >= 0.5f || m_Life <= 0.0f) {
            m_IsKnockBack = true;
            m_KnockBackPower = CLAMP(M_MaxKnockBackPower * (_damage / MaxLife()), M_MaxKnockBackPower / 2.0f, M_MaxKnockBackPower);
            m_KnockBackVec = (transform().position() - _other.transform().position()).normalized();
            m_KnockBackVec.y = 0.0f;
        }

        if (!m_IsInScreen) {//  Effect
            const GSvector3
                pos_{ gsRandf(-0.25f,0.25f),gsRandf(0.0f,1.0f),0.0f },
                sca_{ transform().localScale() };
            const GSuint effect_ = Effect::Play(Hit01M, &transform(), pos_, GSquaternion::identity(), sca_);
            const GScolor4 color_{ 1.0f,0.0f,0.0f,1.0f };
            gsSetEffectColor(effect_, &color_);
        }

        if (m_Life <= 0.0f) m_Player.lock()->OnHeal(4.0f);
    }
}

void EnemySmall::StateUpdate(float delta_time)
{
    switch (m_State)
    {
    case BoidsActor::Move:
        MoveUpdate(delta_time);
        break;
    case BoidsActor::Attack:
        AttackUpdate(delta_time);
        break;
    case BoidsActor::Damage:
        DamageUpdate(delta_time);
        break;
    case BoidsActor::Dead:
        DeadUpdate(delta_time);
        break;
    default:
        break;
    }
}

void EnemySmall::MoveUpdate(float delta_time)
{
    auto& targetActor_ = !m_AttackTarget.expired() ? m_AttackTarget : m_Player;
    if (targetActor_.expired() || IsInGroup(targetActor_.lock().get()))
    {
        m_AttackTarget.reset();
        return;
    }

    GSvector3 lookPos_{ targetActor_.lock()->transform().position() - transform().position() };
    float lookAngle_{ GSvector3::angle(transform().forward(),lookPos_.normalized()) };

    if (!m_IsFindTarget && !(abs(lookAngle_) <= M_ViewAngle && lookPos_.length() <= M_EyeSite)) {
        lookPos_ = GSvector3::zero();
    }
    else if (lookPos_.length() > M_EyeSite) {
        lookPos_ = GSvector3::zero();
    }
    else if (lookPos_.length() < collider().GetRadius()) {
        lookPos_ = -lookPos_ * m_Param.isolation;
    }
    else if (lookPos_.length() <= m_AttackLength) {
        ChangeState(Attack, { Motion_AttackR1, false });
        m_AttackTarget = targetActor_;
        return;
    }

    lookPos_.y = 0.0f;
    lookPos_.normalize();

    if (lookPos_.length() > 0.0f) {
        m_IsTogether = true;
        if (!m_IsFindTarget) FindTarget();
    }
    else {
        m_IsTogether = false;
        if (m_IsFindTarget) MissTarget();
    }

    //  blend boid vector
    lookPos_ = BoidVector(lookPos_);

    float speed_{ !m_IsFindTarget ? 1.0f : 2.0f };
    if (m_Parent != nullptr && m_Parent->IsTogether() && speed_ == 1.0f)speed_ *= 1.25f;

    // animation controll
    if (speed_ > 1.0f)ChangeMotion(Motion_Jog, true);
    else if (lookPos_.length() >= 0.1f)ChangeMotion(Motion_Walk, true);
    else ChangeMotion(Motion_Idle, true);


    float deltaTime{ delta_time / 60.0f };
    lookPos_.y = 0.0f; lookPos_.normalize();

    GSvector3 pos_{ transform().position() };
    GSquaternion rot_{ transform().rotation() };

    //  transform
    if (lookPos_.length() > 0.0f) {
        pos_ = pos_ + transform().forward() * lookPos_.length() * speed_ * deltaTime;
        rot_ = GSquaternion::slerpUnclamped(rot_, GSquaternion::lookRotation(lookPos_), 2.0f * deltaTime);
    }

    transform().position(pos_);
    transform().rotation(rot_);
}

void EnemySmall::AttackUpdate(float delta_time)
{
    if (m_AttackTarget.expired() || IsInGroup(AttackTarget()))
    {
        m_AttackTarget.reset();
        ChangeState(Move, { Motion_Idle, true });
        return;
    }
    const GSvector3 target_{ AttackTarget()->transform().position() };

    m_StateTimer += delta_time;

    if (!m_InAttack && m_StateTimer >= (0.25f * 60)) {
        GSvector3 pos_{ transform().position() + transform().forward() };
        pos_.y += 0.25f;
        if (IsLength(1)) {
            AttackTarget()->OnDamage(m_AttackPower, *this);
        }
        else {
            m_World->add_actor(new AttackColliderInBoids{
                m_World,this,
                Spheres{{0.5f,pos_}},
                "EnemyAttackTag","EnemyAttack",
                60.0f,0.0f,m_AttackPower }
                );
        }
        m_InAttack = true;
    }

    GSvector3 lookVec_{ target_ - transform().position() };

    lookVec_.y = 0.0f;
    if (lookVec_.length() > 0.0f) {
        GSquaternion rot_{ GSquaternion::lookRotation(lookVec_.normalized()) };
        rot_ = GSquaternion::slerpUnclamped(transform().rotation(), rot_, 1.0f * (delta_time / 60.0f));
        transform().rotation(rot_);
    }

    if (m_StateTimer > m_Mesh.motion_end_time()) {
        if (lookVec_.length() > m_AttackLength || m_Motion.ID == Motion_AttackR3) {
            ChangeState(Move, { Motion_Idle, true });
            m_AttackTarget.reset();
        }
        else {
            GSuint motion_{ m_Motion.ID + 1 };
            ChangeState(Attack, { motion_, false });
        }

        m_InAttack = false;
    }
}

void EnemySmall::DamageUpdate(float delta_time)
{
    m_StateTimer += delta_time;

    if (m_IsKnockBack) {
        const float deltaTime{ delta_time / 60.0f };
        m_KnockBackPower -= (M_MaxKnockBackPower)*deltaTime;
        m_KnockBackPower = CLAMP(m_KnockBackPower, 0.01f, M_MaxKnockBackPower);
        GSvector3 pos{ transform().position() };
        GSvector3 vec{ m_KnockBackVec + transform().up() * 1.25f };
        transform().position(pos + vec.normalized() * m_KnockBackPower * deltaTime);
    }

    if (m_StateTimer > m_Mesh.motion_end_time()) {
        if (m_Life <= 0.0f) {
            enable_collider_ = false;
            ChangeState(Dead, { Motion_Death, false });
        }
        else if (!m_IsKnockBack || m_IsLanding) {
            enable_collider_ = true;
            ChangeState(Move, { Motion_Idle, true });
        }
    }
}

void EnemySmall::DeadUpdate(float delta_time)
{
    m_StateTimer += delta_time;

    if (m_Mesh.motion_end_time() <= m_StateTimer) {
        const GSvector3& pos_{ transform().position() };
        Effect::Play(Explosion_M, pos_);
        gsPlaySE(SE_ExplosionSmall);

        die();
    }
}

void EnemySmall::FindTarget()
{
    m_IsFindTarget = true;
    GSvector3 pos{ transform().position() };
    pos.y += 1.5f;
    Effect::Play(Exclamation, pos);
}

void EnemySmall::MissTarget()
{
    m_IsFindTarget = false;
    GSvector3 pos{ transform().position() };
    pos.y += 1.5f;
    Effect::Play(Question, pos);
}

void EnemySmall::FieldCollider()
{
    GSvector3 center{ GSvector3::zero() };
    GSvector3 pos_{ transform().position() };

    Line line;
    line.start = pos_ + collider_.Get(0).center;
    line.end = pos_ + GSvector3{ 0.0f, -0.1f, 0.0f };

    if (m_World->field()->collide(line, &center)) {
        pos_.y = center.y;
        transform().position(pos_);

        if (!m_IsLanding) {
            m_IsLanding = true;
            m_Gravity = 0.0f;
            m_IsKnockBack = false;
        }
    }
    else {
        m_IsLanding = false;
    }
}

