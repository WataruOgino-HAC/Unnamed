#include "EnemyHyena.h"

#include"Camera/Camera.h"

#include"Rendering/Effect.h"
#include<GSeffect.h>
#include"World/World.h"
#include"Rendering/Field.h"
#include"Collision/Line.h"
#include<imgui/imgui.h>
#include"Collision/AttackCollider.h"
#include"Tween/Tween.h"

std::weak_ptr<Actor> EnemyHyena::m_Player;
const Camera* EnemyHyena::m_Camera{ nullptr };

EnemyHyena::EnemyHyena(IWorld* _world, const GSvector3& _pos, GSuint _bufferId, float _scale)
    :EnemyHyena(_world, _pos, _bufferId, _scale, 0.0f)
{
}

EnemyHyena::EnemyHyena(IWorld* _world, const GSvector3& _pos, GSuint _bufferId, float _scale, const float _rotation)
{
    m_World = _world;
    name_ = "HyenaEnemy";

    collider_ = BoundingSphere{ 0.5f,{0.0f,0.25f,0.0f} };
    collider_ += BoundingSphere{ 0.2f,{0.0f,1.0f,0.0f} };
    collider_ += BoundingSphere{ 0.2f,{0.0f,1.0f,0.0f} };

    m_Mesh = AnimatedMesh{ Mesh_Dog };
    m_Mesh.Buffer()->bufferID = _bufferId;

    transform().position(_pos);
    m_Life = 2.0f;
    m_Life *= _scale;
    m_AttackPower *= _scale;

    Initialize();

    transform().rotation(GSquaternion::euler(0.0f, _rotation, 0.0f));
}

void EnemyHyena::start()
{
    m_MaxLife = m_Life;
    m_Player = m_World->find_actor("Player");
    m_Camera = m_World->camera();
}

void EnemyHyena::update(float delta_time)
{
    EnemyUpdate(delta_time);
    BoidUpdate(delta_time);

    GravityUpdate(delta_time);
    FieldCollider();

    StateUpdate(delta_time);

    if (m_IsInScreen) {
        m_Mesh.change_motion(m_Motion);
        if (m_IsAnimated) m_Mesh.update(delta_time);
        m_Mesh.apply_root_motion(transform_);
        m_Mesh.transform(transform().localToWorldMatrix());
    }

    const auto& ms_{ m_Mesh.bone_matrices() };
    collider_.Get(1).center = ms_[0].position();
    collider_.Get(2).center = ms_[11].position();
}

void EnemyHyena::react(Actor& other, int _num, GSvector3 _center)
{
    BoidReact((BoidsActor&)other, _num, _center);
}

void EnemyHyena::OnDamage(float _damage, Actor& _other)
{
    if (!enable_collider_)return;

    m_Life -= _damage;
    enable_collider_ = false;
    ChangeState(Damage, Motion{ MotionDamage,false });

    m_AttackTarget = _other.ptr();
    m_IsTogether = true;

    if (_other.eachTag("PlayerAttackTag")) {
        if ((_damage / MaxLife()) >= 0.5f || m_Life <= 0.0f) {
            m_IsKnockBack = true;
            m_KnockBackPower = M_MaxKnockBackPower * (_damage / MaxLife());
            m_KnockBackVec = (transform().position() - _other.transform().position()).normalized();
            m_KnockBackVec.y = 0.0f;
        }

        if (!m_IsInScreen) {// Effect
            const GSvector3
                pos_{ gsRandf(-0.25f,0.25f),gsRandf(0.0f,1.0f),0.0f },
                sca_{ transform().localScale() };
            const GSuint effect_ = Effect::Play(Hit01M, &transform(), pos_, GSquaternion::identity(), sca_);
            const GScolor4 color_{ 1.0f,0.0f,0.0f,1.0f };
            gsSetEffectColor(effect_, &color_);
        }

        if (m_Life <= 0.0f)m_Player.lock()->OnHeal(6.0f);
    }
}

void EnemyHyena::StateUpdate(float delta_time)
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

void EnemyHyena::MoveUpdate(float delta_time)
{
    auto& target_ = !m_AttackTarget.expired() ? m_AttackTarget : m_Player;
    if (target_.expired() || IsInGroup(target_.lock().get())) {
        m_AttackTarget.reset();
        return;
    }
    GSvector3 lookPos_{ target_.lock()->transform().position() - transform().position() };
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
    else if (lookPos_.length() <= M_AttackLength + M_AttackSubLength) {
        ChangeState(Attack, { MotionAttack, true });
        m_AttackTarget = target_;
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

    float speed_{ M_MoveSpeed * (!m_IsFindTarget ? 1.0f : 2.0f) };
    if (m_Parent != nullptr && m_Parent->IsTogether() && speed_ == M_MoveSpeed)speed_ *= 1.25f;

    // animation controll
    if (speed_ > M_MoveSpeed)ChangeMotion(MotionRun, true);
    else if (lookPos_.length() >= 0.1f)ChangeMotion(MotionWalk, true);
    else ChangeMotion(MotionIdle, true);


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

void EnemyHyena::AttackUpdate(float delta_time)
{
    if (m_AttackTarget.expired() || IsInGroup(AttackTarget())) {
        ChangeState(Move, { MotionIdle, true });
        m_AttackTarget.reset();
        return;
    }

    const GStransform target_{ AttackTarget()->transform() };
    GSvector3 lookVec_{ target_.position() - transform().position() };

    if (!m_InAttack) {
        if (lookVec_.length() >= (M_AttackLength + M_AttackSubLength)) {
            ChangeState(Move, { MotionIdle,true });
        }
        else if (lookVec_.length() <= (M_AttackLength - M_AttackSubLength)) {
            lookVec_ *= -1;
        }
        else {
            GSvector3 attackPos{ target_.position() }; attackPos.y += 1.5f;
            m_AttackVec = attackPos - transform().position();
            m_InAttack = true;
        }
    }
    const float deltaTime = delta_time / 60.0f;

    if (m_InAttack) {
        const float delayTime{ 2.5f };
        const float maxLength{ M_AttackLength + M_AttackSubLength };
        const float minLength{ M_AttackLength - M_AttackSubLength };

        if (m_IsAttack) {
            m_StateTimer += deltaTime;
            GSvector3 pos_{ transform().position() };
        }

        if (!m_IsAttack) {
            if (lookVec_.length() > maxLength || lookVec_.length() < minLength)
            {
                m_InAttack = false;
                m_StateTimer = 0.0f;
            }
            else if (m_IsAttack = (10 <= abs(GSvector3::angle(transform().forward(), target_.position()))))
            {
                if (m_IsAttack) {
                    GSuint effect_ = Effect::Play(Charge, transform().position());
                    if (m_AttackTarget.lock()->name() == "Player")gsPlaySE(Alarm);
                    ChangeMotion(MotionIdle, true);

                    Tween::Value(0.0f, 0.0f, 0.0f, [=](float val) {
                        gsStopEffect(effect_); }
                    ).Delay(delayTime * 60.0f);
                }
            }
        }
        else if (m_IsAttack && m_StateTimer < delayTime) {
        }
        else if (m_IsAttack) {
            const float time_{ 0.25f };
            const float strength{ m_AttackVec.length() / time_ };
            GSvector3 pos_{ transform().position() + transform().forward().normalized() * strength * deltaTime };
            transform().position(pos_);
            enable_collider_ = false;

            if (m_StateTimer >= (delayTime + time_)) {
                m_World->add_actor(new AttackCollider{
                    m_World,Spheres{Sphere{1.5f,transform().position()}},
                    "EnemyAttackTag","Explosion",{""},
                    4.0f,0.0f,m_AttackPower
                    }
                );

                die();
                Effect::Play(Explosion_L, transform().position());
                gsPlaySE(SE_ExplosionSmall);
            }
        }
    }

    lookVec_.y = 0.0f;
    if (lookVec_.length() > 0.0f) {
        if (!m_InAttack) {
            GSvector3 pos_{ transform().position() };
            pos_ = pos_ + transform().forward() * (M_MoveSpeed * 2.0f) * deltaTime;
            transform().position(pos_);
        }

        GSquaternion rot_{ GSquaternion::lookRotation(lookVec_.normalized()) };
        rot_ = GSquaternion::slerpUnclamped(transform().rotation(), rot_, 2.0f * deltaTime);
        transform().rotation(rot_);
    }
}

void EnemyHyena::DamageUpdate(float delta_time)
{
    m_StateTimer += delta_time;

    if (m_IsKnockBack) {
        const float deltaTime{ delta_time / 60.0f };
        m_KnockBackPower -= (M_MaxKnockBackPower / 0.5f) * deltaTime;
        m_KnockBackPower = CLAMP(m_KnockBackPower, 0.01f, M_MaxKnockBackPower);
        GSvector3 pos{ transform().position() };
        GSvector3 vec{ m_KnockBackVec + transform().up() * 1.25f };
        transform().position(pos + vec.normalized() * m_KnockBackPower * deltaTime);
    }

    if (m_StateTimer > m_Mesh.motion_end_time()) {
        if (m_Life <= 0.0f) {
            enable_collider_ = false;
            ChangeState(Dead, { MotionDeath,false });
        }
        else {
            enable_collider_ = true;
            ChangeState(Move, { MotionIdle,true });
        }
    }
}

void EnemyHyena::DeadUpdate(float delta_time)
{
    m_StateTimer += delta_time;

    if (m_StateTimer > m_Mesh.motion_end_time()) {
        Effect::Play(Explosion_M, transform().position());
        gsPlaySE(SE_ExplosionSmall);
        die();
    }
}

void EnemyHyena::FindTarget()
{
    m_IsFindTarget = true;
    GSvector3 pos{ transform().position() };
    pos.y += 1.5f;
    Effect::Play(Exclamation, pos);
}

void EnemyHyena::MissTarget()
{
    m_IsFindTarget = false;
    GSvector3 pos{ transform().position() };
    pos.y += 1.5f;
    Effect::Play(Question, pos);
}

void EnemyHyena::FieldCollider()
{
    GSvector3 center{ GSvector3::zero() };
    GSvector3 pos_{ transform().position() };

    Line line;
    line.start = pos_ + GSvector3{ 0.0f,1.5f,0.0f };
    line.end = pos_ + GSvector3{ 0.0f, -0.125f, 0.0f };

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
