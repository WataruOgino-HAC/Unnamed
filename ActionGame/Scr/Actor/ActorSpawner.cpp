#include "ActorSpawner.h"

#include"Rendering/Field.h"
#include"Collision/Line.h"

#include"Assets.h"

#include"Character/Player.h"

#include"UI/PlayerHP.h"

#include"Actor/Boids/BoidsManager.h"
#include"Character/EnemySmall.h"
#include"Character/EnemyHyena.h"

#include"Rendering/InstancingData.h"
#include"Rendering/InstancingManager.h"

#include"Goal.h"

#include"Weapon/WeaponSword.h"
#include"Weapon/WeaponSpear.h"
#include"Camera/Camera.h"

#include"Tween/Tween.h"
#include"GSeffect.h"

#include"GameManager.h"
#include<TimeManager.h>


ActorSpawner::ActorSpawner(IWorld* _world, float _enemySpan)
{
    m_World = _world;

    transform().position(GSvector3::zero());

    m_SpawnMode = Span;
    m_EnemyTime[0] = _enemySpan;
    m_WeaponTimer = 5.0f;

    m_Player.reset(new Player{ m_World,m_PlayerPos });
    m_World->add_actor(m_Player);
    m_World->add_UI(new PlayerHP{ &m_Player->GetLife(),PlayerHP_Field,PlayerHP_Gage,GSvector2{16,16},nullptr,GSvector2{1.0f,0.75f} });

    m_BoidsManager = new BoidsManager(m_World);
    m_BoidsManager->SetMaxBoidsSize(WaveEnemyCount() / M_FieldBoidsCount);
    m_World->add_actor(m_BoidsManager);

    m_BufferID.push_back(m_World->instancing()->CreateStrageBuffer(Mesh_EnemySmall, ShaderInstancing, 1024));
    m_BufferID.push_back(m_World->instancing()->CreateStrageBuffer(Mesh_Dog, ShaderInstancing, 1024));

    m_WaveTimer = WaveTime();
    m_Wave = 1;
    m_EnemyTimer = 1.0f;
}

void ActorSpawner::start()
{
    m_PlayerPos.x = gsRandf(-32.0f, 32.0f);
    m_PlayerPos.z = gsRandf(-32.0f, 32.0f);
    SetFieldHeight(m_PlayerPos);
    GSvector3 goalPos_{ m_PlayerPos };
    while ((m_PlayerPos - goalPos_).length() < 64.0f) {
        goalPos_.x = gsRandf(-128.0f, 128.0f);
        goalPos_.z = gsRandf(-123.0f, 123.0f);
        SetFieldHeight(goalPos_);
        goalPos_.y += 0.25f;
    }

    m_Player->transform().position(m_PlayerPos);

    m_World->add_actor(new Goal{ m_World, goalPos_ });
}

void ActorSpawner::update(float delta_time)
{
    if (m_Player == nullptr)return;
    float deltaTime{ delta_time / 60.0f };

    m_EnemyTimer -= deltaTime;
    m_WaveTimer -= deltaTime;
    m_WeaponTimer -= deltaTime;

    const GSvector3& pPos_{ m_Player->transform().position() };

    //  Spawn Enemy
    if (m_EnemyTimer <= 0.0f) {
        const int countEnemyInWorld{ m_World->count_actor_with_tag("EnemyTag") };
        const int maxSpawnCount{ WaveEnemyCount() };
        const int spawnCount{ CLAMP(maxSpawnCount - countEnemyInWorld,0,m_MaxEnemySpawn) };

        if (spawnCount > 0) {
            if (m_Wave < MaxWave() || countEnemyInWorld < 512 || TimeManager::FPS() > 35.0f) {

                const float& l_{ m_EnemySpawnLength };

                //  calc Position
                GSvector3 pos_{ gsRandf(-1.0f,1.0f),0.0f,gsRandf(-1.0f,1.0f) };
                pos_ = pPos_ + pos_.normalized() * gsRandf(8.0f, l_);
                pos_.x = CLAMP(pos_.x, -130.0f, 130.0f); pos_.z = CLAMP(pos_.z, -130.0f, 130.0f);
                SetFieldHeight(pos_); pos_.y += 0.375f;

                //  spawn Enemy & Effect
                m_SpawnEffect.push(gsPlayEffect(Aura02_Dark, &pos_));
                const float delay{ 15.0f };
                for (int i = 0; i <= spawnCount; ++i) {
                    if (i != spawnCount) {
                        Tween::Value(0.0f, 0.0f, 0, [=](float) {
                            auto enemy_{ ChoiceEnemy(pos_) };
                            if (enemy_ != nullptr)m_World->add_actor(enemy_);
                            }).Delay(i * delay);
                    }
                    else {  // Effect
                        Tween::Value(1.0f, 0.0f, 60,
                            [=](float val) {
                                GScolor color{ 1.0f,1.0f,1.0f,val };
                                gsSetEffectColor((GSuint)m_SpawnEffect.front(), &color);
                            }
                        ).Delay(i * delay).OnComplete(
                            [=] {
                                //  delete effect
                                auto handle{ m_SpawnEffect.front() };
                                gsStopEffect(handle);
                                m_SpawnEffect.pop();
                            }
                        );
                    }
                }
                m_EnemyTimer = EnemySpawnTime() + ((delay / 60.0f) * spawnCount) / 8.0f;
            }
        }
    }

    if (m_WaveTimer <= 0.0f) {
        if (m_SpawnMode == Span)m_EnemyTime[0] = CLAMP(m_EnemyTime[0] - 0.25f, 0.1f, 60.0f);
        m_Wave += 1;
        m_BoidsManager->SetMaxBoidsSize(WaveEnemyCount() / M_FieldBoidsCount);

        const unsigned int maxWave_{ 20 };
        const float rate_{ 100.0f / maxWave_ };

        m_WaveTimer = WaveTime();;
    }

    {//  Spawn Weapon
        bool isSpawn{ false };
        GSvector3 pos{ GSvector3::one() * 6.0f };

        if (isSpawn = m_WeaponTimer <= 0.0f) {
            const float clamp_{ 32.0f };
            //pos = player;
            pos.x = CLAMP(gsRandf(pPos_.x - clamp_, pPos_.x + clamp_), -126.0f, +126.0f);
            pos.z = CLAMP(gsRandf(pPos_.z - clamp_, pPos_.z + clamp_), -126.0f, +126.0f);
        }
        else if (isSpawn = gsGetKeyTrigger(GKEY_UPARROW)) {
            pos = m_Player->transform().position();
        }

        if (isSpawn) {
            m_World->field()->SetHeight(&pos);
            auto weapon{ ChoiceWeapon(pos) };
            if (weapon != nullptr)m_World->add_actor(weapon);
            m_WeaponTimer = m_WeaponTime;
        }
    }

    if (gsGetKeyTrigger(GKEY_O))m_EnemyTimer = 0.0f;
}

void ActorSpawner::SetPlayerPos(const GSvector3& _pos)
{
    m_PlayerPos = _pos;
}

void ActorSpawner::SetEnemySpawnSpan(float _time)
{
    m_SpawnMode = Span;
    m_EnemyTime[0] = _time;
}

void ActorSpawner::SetEnemySpawnRand(float _min, float _max)
{
    m_SpawnMode = Rand;
    m_EnemyTime[0] = _min;
    m_EnemyTime[1] = _max;
}

float ActorSpawner::EnemySpawnTime() const
{
    switch (m_SpawnMode) {
    case Span:
        return m_EnemyTime[0];
    case Rand:
        return gsRandf(m_EnemyTime[0], m_EnemyTime[1]);
    }

    return 0.0f;
}

void ActorSpawner::SetFieldHeight(GSvector3& _pos)
{
    _pos.y = 6.0f;
    Line line_{ _pos,{_pos.x,_pos.y - 8.0f,_pos.z} };

    //  set field height
    m_World->field()->collide(line_, &_pos);
}

float ActorSpawner::WaveTime() const
{
    return M_MaxTime / m_WaveEnemyCount.size();
}

int ActorSpawner::WaveEnemyCount()
{
    int wave_ = m_Wave;
    const unsigned int maxWave_{ m_WaveEnemyCount.size() };

    wave_ = CLAMP(wave_, 1, maxWave_);

    return m_WaveEnemyCount[wave_ - 1];
}

int ActorSpawner::MaxWave() const
{
    return m_WaveEnemyCount.size();
}

float ActorSpawner::WaveRate() const
{
    return m_Wave / float(m_WaveEnemyCount.size() / 5.0f);
}

Actor* ActorSpawner::ChoiceWeapon(const GSvector3& _pos)
{
    const int n{ gsRand(0,2) };
    Actor* weapon_{ nullptr };
    GSvector3 pos_{ _pos };

    switch (n) {
    case 0:
    case 1:
        pos_ = { _pos.x,_pos.y + 1.0f,_pos.z };
        weapon_ = new WeaponSword{ m_World,{_pos.x,_pos.y + 16.0f,_pos.z} };
        break;
    case 2:
        pos_ = { _pos.x,_pos.y + 1.0f,_pos.z };
        weapon_ = new WeaponSpear{ m_World,{_pos.x,_pos.y + 16.0f,_pos.z} };
        break;
    default:
        weapon_ = nullptr;
        break;
    }

    if (weapon_ == nullptr)return weapon_;

    Tween::Vector3(weapon_->transform().position(), pos_, 30.0f, [=](const GSvector3& _position) {
        weapon_->transform().position(_position); }
    ).OnComplete([=] {
        GSvector3 vec_{ m_Player->transform().position() - pos_ };
        float
            r{ 1.0f - (vec_.x >= 0.0f ? +vec_.x / 32.0f : 0.0f) },
            l{ 1.0f - (vec_.x <= 0.0f ? -vec_.x / 32.0f : 0.0f) };

        weapon_->is_enable(true);
        GameManager::GetInput().SetVibration(l, r, 30.0f); }
    );
    weapon_->is_enable(false);
    return weapon_;
}

Actor* ActorSpawner::ChoiceEnemy(const GSvector3& _pos)
{
    const int n{ gsRand(0,8) };
    Actor* enemy_{ nullptr };

    switch (n)
    {
    case 0:
        enemy_ = new EnemyHyena{ m_World,_pos,m_BufferID[1],WaveRate(),gsRandf(0.0f,360.0f) };
        break;
    default:
        enemy_ = new EnemySmall{ m_World,_pos,m_BufferID[0],WaveRate(),gsRandf(0.0f,360.0f) };
        break;
    }

    return enemy_;
}
