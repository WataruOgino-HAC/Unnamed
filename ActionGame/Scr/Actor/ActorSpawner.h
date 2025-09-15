#ifndef ACTOR_SPONER_H_
#define ACTOR_SPONER_H_

#include"Actor/Actor.h"

#include<vector>
#include<array>
#include<queue>

class Player;
class BoidsManager;

class ActorSpawner :public Actor {
private:
    enum SpawnMode {
        Span,
        Rand,
    };

public:
    ActorSpawner(IWorld* _world, float _enemySpan);

    void start()override;
    void update(float delta_time)override;

    void SetPlayerPos(const GSvector3& _pos);
    void SetEnemySpawnSpan(float _time);
    void SetEnemySpawnRand(float _min, float _max);

private:
    float EnemySpawnTime()const;

    void SetFieldHeight(GSvector3& _pos);

    float WaveTime()const;

    int WaveEnemyCount();
    int MaxWave()const;

    float WaveRate()const;

    Actor* ChoiceWeapon(const GSvector3& _pos);
    Actor* ChoiceEnemy(const GSvector3& _pos);

private:
    GSvector3 m_PlayerPos{ GSvector3::zero() };

    SpawnMode m_SpawnMode{ Span };
    std::array<float, 2>m_EnemyTime{ 0.5f,0.0f };
    float m_EnemyTimer{ 0.0f };

    int m_Wave{ 1 };
    const float M_MaxTime{ 60.0f * 5.0f };
    float m_WaveTimer{ 0.0f };
    const std::vector<int> m_WaveEnemyCount{ 32 + 16,64, 64 + 32, 128,128 + 64,256,256 + 128,512,1024 };

    const float m_WeaponTime{ 20.0f };
    float m_WeaponTimer{ 0.0f };

    std::shared_ptr<Player> m_Player{ nullptr };
    BoidsManager* m_BoidsManager{ nullptr };
    const int M_FieldBoidsCount{ 8 };

    std::vector<GSuint>m_BufferID{};

    const int m_MaxEnemySpawn{ 16 };
    const float m_EnemySpawnLength{ 16.0f + 8.0f + 4.0f };

    std::queue<GSuint> m_SpawnEffect;
};

#endif
