#ifndef ENEMY_HYENA_H_
#define ENEMY_HYENA_H_

#include"Actor/Boids/BoidsActor.h"

class Camera;

class EnemyHyena :public BoidsActor {
private:
    enum MotionID
    {
        MotionIdle,
        MotionWalk,
        MotionRun,

        MotionAttack = MotionRun,

        MotionDamage,
        MotionDeath,
    };
public:
    EnemyHyena(IWorld* _world, const GSvector3& _pos,GSuint _bufferId, float _scale);
    EnemyHyena(IWorld* _world, const GSvector3& _pos,GSuint _bufferId, float _scale, const float _rotation);

    virtual void start()override;
    virtual void update(float delta_time)override;

    virtual void react(Actor& other, int _num, GSvector3 _center)override;

    virtual void OnDamage(float _damage, Actor& _other)override;

private:
    void StateUpdate(float delta_time);
    void MoveUpdate(float delta_time);
    void AttackUpdate(float delta_time);
    void DamageUpdate(float delta_time);
    void DeadUpdate(float delta_time);

    void FindTarget();
    void MissTarget();

    void FieldCollider();

private:
    static std::weak_ptr<Actor> m_Player;
    static const Camera* m_Camera;

    const float M_MoveSpeed{ 2.0f };

    const float M_EyeSite{ 16.0f };
    const float M_ViewAngle{ 110.0f };

    bool m_IsFindTarget{ false };

    bool m_IsLanding{ false };

    bool m_InAttack{ false };
    const float M_AttackLength{ 6.0f };
    const float M_AttackSubLength{ 0.5f };
    float m_AttackPower{ 8.0f };
    GSvector3 m_AttackVec{ GSvector3::zero() };
    bool m_IsAttack{ false };

    bool m_IsKnockBack{ false };
    GSvector3 m_KnockBackVec{ 0.0f,4.0f,4.0f };
    float m_KnockBackPower{ 0.0f };
    const float M_MaxKnockBackPower{ 8.0f };
};

#endif
