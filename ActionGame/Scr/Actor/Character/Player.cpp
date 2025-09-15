#include "Player.h"

#include<imgui/imgui.h>
#include<GSeffect.h>
#include"Rendering/Effect.h"

#include"Assets.h"
#include"TextLoader/TextLoadManager.h"

#include"World/World.h"
#include"Rendering/Field.h"
#include"Collision/Line.h"
#include"Collision/AttackCollider.h"

#include"Action/Punch.h"
#include"Action/Sword.h"

#include"Weapon/Weapon.h"
#include"UI/UI.h"
#include"Tween/Tween.h"

Player::Player(IWorld* world, const GSvector3 position)
{
    m_World = world;
    name_ = "Player";
    tag_ = "PlayerTag";

    m_ActionManager = new ActionManager{ world };
    m_ActionManager->SumonUI(world);

    m_MaxLife = 128.0f;
    m_Life = m_MaxLife;

    m_Mesh = AnimatedMesh{ Mesh::Mesh_Player };
    m_Mesh.CreateBuffer(ShaderInstancing, 1);

    collider_ = Sphere{ 1.0f,{0.0f,1.0f,0.0f} };
    collider_ += Sphere{ 0.4f,{0.0f,0.3f,0.0f} };
    collider_ += Sphere{ 0.3f, { 0.0f,0.9f,0.0f } };
    collider_ += Sphere{ 0.3f, { 0.0f,1.5f,0.0f } };

    transform().position(position);

    m_IsEnable = true;
}

Player::~Player()
{
    m_ActionManager->End();
    delete m_ActionManager;
}

void Player::load()
{
}

void Player::start()
{
    Action* punch_{ new Punch{ m_World,&m_Motion,&m_Mesh } };
    punch_->Manager(m_ActionManager);

    m_ActionManager->Add(punch_);
    ChangeState(Spawn, { MotionSpawn,false });
}

void Player::update(float delta_time)
{
    if (m_Input.GetKeyTrigger(GKEY_P)) {
        m_IsUnDead = !m_IsUnDead;

        UI* ui{ m_World->find_UI("PlayerHP") };
        if (ui != nullptr) {
            GScolor4 color{ 1.0f,1.0f,1.0f,m_IsUnDead ? 0.5f : 1.0f };
            ui->SetColor(color);
        }
    }

    if (m_Input.GetState(GS_XBOX_PAD_LEFT_SHOULDER) && m_Input.GetState(GS_XBOX_PAD_RIGHT_SHOULDER)) {
        m_Life -= (MaxLife() / 1.0f) * delta_time / 60.0f;
    }
    else if (m_Input.GetState(GS_XBOX_PAD_LEFT_THUMB) && m_Input.GetState(GS_XBOX_PAD_RIGHT_THUMB)) {
        m_Life += (MaxLife() / 1.0f) * delta_time / 60.0f;
    }
    else {
        m_Life -= (MaxLife() / 90.0f) * delta_time / 60.0f;
    }

    m_Life = CLAMP(m_Life, 0.0f, MaxLife());

    UpdateState(delta_time);

    if (m_Life <= 0.0f && !(m_State == Damage || m_State == Dead) && !m_IsUnDead) {
        ChangeState(Damage, { MotionDamage,false });
        enable_collider_ = false;
    }
    else if (m_Life <= (MaxLife() / 4.0f)) {

        m_SparkTimer -= delta_time / 60.0f;

        if (m_SparkTimer <= 0.0f) {
            m_SparkTimer = gsRandf(M_SparkTime / 2.0f, M_SparkTime * 2.0f);

            const GSvector3 pos_{ gsRandf(-0.25f,0.25f),gsRandf(0.0f,2.0f),0.0f };
            Effect::Play(Spark02, &transform(), pos_, GSquaternion::identity());
        }
    }

    if (m_IsInvisible && !enable_collider_) {
        m_InvisibleTimer -= delta_time / 60.0f;

        if (m_InvisibleTimer <= 0.0f) {
            m_IsInvisible = false;
            enable_collider_ = true;
        }
    }

    if (m_State != Dead) {
        if (!m_IsLanding)GravityUpdate(delta_time);
        FieldCollide();
    }

    if (m_IsEnable) {
        m_Mesh.change_motion(m_Motion);
        m_Mesh.update(delta_time);
        m_Mesh.apply_root_motion(transform());
        m_Mesh.transform(transform().localToWorldMatrix());
    }

    std::vector<GSmatrix4>ms_ = m_Mesh.bone_matrices(); {
        GSvector3 pos_{ ms_[0].position() };
        pos_.y += 0.375f;
        collider_.Get(1).center = pos_;
        collider_.Get(2).center = ms_[2].position();
        collider_.Get(3).center = ms_[48].position();
    }

    GSvector3 pos_{ transform().position() };
    pos_.x = CLAMP(pos_.x, -128.0f, 128.0f); pos_.z = CLAMP(pos_.z, -128.0f, 128.0f);
    transform().position(pos_);

#ifdef _DEBUG
    UpdateGUI(delta_time);
#endif
}

void Player::draw() const
{
    if (m_IsEnable)m_Mesh.drawInstancing(ShaderInstancing);

#ifdef _DEBUG
    if (enable_collider_)collider().draw();
#endif
}

//void Player::draw_shadow_map() const
//{
//    m_Mesh.drawInstancing(ShaderInstancing);
//}

void Player::react(Actor& _other)
{
    if (_other.tag() == "WeaponTag") {
        Weapon* weapon_{ (Weapon*)&_other };
        if (!weapon_->IsGotten()) {
            auto& bones{ m_Mesh.bone_matrices() };
            ((Weapon*)&_other)->Get(m_ActionManager, &m_Mesh, &m_Motion, &bones[29], &bones[5]);
        }
    }
    else if (_other.name() == "Goal") {
        GSvector3 pos{ transform().position() };
        pos.y = _other.transform().position().y;
        transform().position(pos);
    }
}

void Player::OnDamage(float _damage, Actor& _other)
{
    if (!enable_collider_)return;

    m_Life -= _damage;
    GSvector3 pos_{ gsRandf(-0.25f,0.25f),gsRandf(0.0f,2.0f),0.0f };
    Effect::Play(Hit01M, &transform(), pos_, GSquaternion::identity());

    m_InvisibleTimer = 0.5f;
    enable_collider_ = false;

    if (_damage >= 5.0f && m_Life > 0.0f && !m_IsUnDead) {
        ChangeState(Damage, { MotionDamage,false });
        m_ActionManager->Reset();
    }
    else {
        m_IsInvisible = true;
    }
}

void Player::OnHeal(float _addLife)
{
    m_Life = CLAMP(m_Life + _addLife, 0.0f, MaxLife());
    m_GameManager->GetData().killCount += 1;
}

void Player::UpdateState(float delta_time)
{
    switch (m_State)
    {
    case Spawn:
        UpdateSpawn(delta_time);
        break;
    case Move:
        MoveUpdate(delta_time);
        break;
    case Damage:
        DamageUpdate(delta_time);
        break;
    case Dead:
        DeathUpdate(delta_time);
        break;
    default:
        break;
    }
}

void Player::UpdateSpawn(float delta_time)
{
    m_StateTimer += delta_time;

    if (m_Mesh.motion_end_time() <= m_StateTimer) {
        enable_collider_ = true;
        ChangeState(Move, { MotionIdle,true });
    }
    else {
        enable_collider_ = false;
    }
}

void Player::MoveUpdate(float delta_time)
{
    m_ActionManager->Update(delta_time);

    if (m_ActionManager->IsAction()) {
        return;
    }

    float deltaTime{ delta_time / 60.0f };

    // calc vector
    GSvector3 vec_{ m_Input.GetVector(m_World) };
    vec_.y = 0.0f;

    GSvector3 pos_{ transform().position() };
    float velocity_{ M_MoveVelocity * vec_.length() };

    if (vec_.length() > 0.75f) {
        ChangeMotion(MotionRun, true);
    }
    else if (vec_.length() > 0.0f) {
        ChangeMotion(MotionWalk, true);
    }
    else if (!m_ActionManager->IsAction() && !m_ActionManager->IsMove()) {
        ChangeMotion(MotionIdle, true);
    }

    // player rotation
    if (vec_.length() > 0.0f) {
        GSquaternion roto_{ GSquaternion::lookRotation(vec_) };
        roto_ = GSquaternion::slerpUnclamped(transform().rotation(), roto_, 0.1f * delta_time);
        transform().rotation(roto_);
    }

    pos_ += vec_ * velocity_ * deltaTime;

    transform().position(pos_);
}

void Player::DamageUpdate(float delta_time)
{
    m_StateTimer += delta_time;

    if (m_Mesh.motion_end_time() * (2.0f / 3.0f) <= m_StateTimer) {
        if (m_Life <= 0.0f) {
            ChangeState(Dead, { MotionDeath,false });
        }
        else {
            ChangeState(Move, m_Motion);
            m_IsInvisible = true;
        }
    }
}

void Player::DeathUpdate(float delta_time)
{
    m_StateTimer += delta_time;

    if (!m_IsEnable) {
        if (m_StateTimer >= M_DeadTime)die();
    }
    else if (m_Mesh.motion_end_time() <= m_StateTimer) {
        const GSvector3& pos_{ transform().position() };
        gsPlayEffect(Explosion_L, &pos_);
        gsPlaySE(SE_ExplosionLarge);
        m_IsEnable = false;
        m_StateTimer = 0.0f;
        GameManager::GetData().playerDead = true;
    }
}

void Player::SetAttackCollider(SeveralSphere& _collide)
{
    m_World->add_actor(new AttackCollider{
        m_World,transform(),_collide,
        "AttackColliderTag","PlayerAttack",tag(),
        120.0f,0.0f });
}

bool Player::IsGetAction(const std::string _name)const
{
    return m_ActionManager->IsGet(_name);
}

void Player::UpdateGUI(float delta_time)
{
    ImGui::Begin("Player"); {
        ImGui::DragFloat3("Position", transform().position());
        ImGui::DragFloat3("Rotation", transform().rotation().eulerAngles());

        ImGui::Text("Life : %.2f / %.2f", m_Life, MaxLife());

        ImGui::Text("Gravity : %.2f / %.2f", m_Gravity, M_MaxGravity);
    }ImGui::End();
}

void Player::ChangeState(State _state, Motion _motion)
{
    m_State = _state;
    ChangeMotion(_motion);
}

void Player::ChangeMotion(GSuint _motion, bool _loop)
{
    ChangeMotion(Motion{ _motion,_loop });
}

void Player::ChangeMotion(Motion _motion)
{
    m_Motion = _motion;
    m_StateTimer = 0.0f;
    m_ActionManager->Reset();
}

void Player::FieldCollide()
{
    GSvector3 center{ GSvector3::zero() };

    GSvector3 pos_{ transform().position() };

    Line line;
    line.start = pos_ + GSvector3{ 0.0f,1.5f,0.0f };
    line.end = pos_ + GSvector3{ 0.0f, -0.005f, 0.0f };

    if (m_World->field()->collide(line, &center))
    {
        if (!m_IsLanding) {
            m_IsLanding = true;
        }

        m_Gravity = 0.0f;
        pos_.y = center.y + 0.01f;
        transform().position(pos_);
    }
    else {
        m_IsLanding = false;
    }
}
