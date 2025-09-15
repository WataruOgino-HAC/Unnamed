#ifndef ENEMY_SMALL_H_
#define ENEMY_SMALL_H_

#include"Actor/Actor.h"
#include"Actor/Boids/BoidsActor.h"

#include"Rendering/AnimatedMesh.h"

class EnemySmall :public BoidsActor {
private:
    enum Motion {
        Motion_Idle,
        Motion_Walk,
        Motion_Jog,

        Motion_Damage,
        Motion_Death,

        Motion_AttackR1,
        Motion_AttackL2,
        Motion_AttackR3,
    };

public:
    EnemySmall(IWorld* _world, const GSvector3 _position,const GSuint _bufferId, const float _scale = 0.8f);
    EnemySmall(IWorld* _world, const GSvector3 _position,const GSuint _bufferId, const float _scale, const float _rotation = 0.0f);

    virtual void start()override;
    virtual void update(float delta_time)override;

    virtual void react(Actor& other, int _num, GSvector3 _center)override;

private:
    void StateUpdate(float delta_time);

    void MoveUpdate(float delta_time);
    void AttackUpdate(float delta_time);
    void DamageUpdate(float delta_time);
    void DeadUpdate(float delta_time);

    virtual void OnDamage(float _damage, Actor& _other)override;

    void FindTarget();
    void MissTarget();

    void FieldCollider();

private:
    bool m_InAttack{ false };
    bool m_IsFindTarget{ false };

    const float M_EyeSite{ 12.0f };
    const float M_ViewAngle{ 64.0f };

    const float M_InvisibleTime{ 0.5f };
    float m_InvisibleTimer{ 0.0f };


    float m_AttackPower{ 1.0f };
    const float m_AttackLength{ 1.25f };

    bool m_IsKnockBack{ false };
    GSvector3 m_KnockBackVec{ 0.0f,4.0f,4.0f };
    float m_KnockBackPower{ 0.0f };
    const float M_MaxKnockBackPower{ 16.0f + 8.0f };

    static std::weak_ptr<Actor> m_Player;

    bool m_IsLanding{ false };
};

#endif
