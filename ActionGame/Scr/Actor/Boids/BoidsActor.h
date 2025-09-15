#ifndef BOIDS_ACTOR_H_
#define BOIDS_ACTOR_H_

#include"Actor/Enemy.h"

#include<functional>
#include<memory>

#include"BoidsController.h"

#include"Rendering/AnimatedMesh.h"

class BoidsActor :public Enemy {
protected:
    struct BoidParamater
    {
        float isolation{ 1.5f };
        float isolationLength{ 1.0f };
        float dispersionLength{ 4.0f };

        float couplingLength{ 8.0f };
        float coupling{ 0.5f };

        float independenceLength{ 16.0f };
    };

public:
    enum State {
        Move,
        Attack,
        Damage,
        Dead,
    };

public:
    virtual void draw()const override;
    //virtual void draw_shadow_map()const override;
    virtual void end() override;

    virtual bool IsInGroup()const;
    virtual bool IsInGroup(const Actor* _actor)const;
    virtual BoidsController* GetParent()const;
    /// <summary>
    /// if parent is not null
    /// do '_function'
    /// </summary>
    /// <param name="_function"></param>
    virtual void OnParent(std::function<void()>_function);

    void SetBoidVector(const GSvector3& _vec);
    GSvector3 BoidVector(const GSvector3& _vec);

    virtual bool IsOverMove();
    virtual void InGroups(BoidsController* _parent);
    virtual void OutGroups();

    virtual void ChangeState(State _state, Motion _motion);
    virtual State GetState()const;

    virtual BoidParamater GetBoidParam()const;

    virtual GSvector3& Velocity();

    bool IsTogehter()const;
    virtual void SetTogether(bool _flag);

    virtual void OnDamage(float _damage, Actor& _other);

protected:
    virtual void Initialize();

    void BoidUpdate(float delat_time);

    virtual void BoidReact(Actor& _other, int _num, GSvector3 _center);

    virtual void ChangeMotion(Motion _motion);
    virtual void ChangeMotion(GSuint _motion, bool _loop);

    virtual void OnAttack(Actor* _other);

    Actor* AttackTarget()const;

protected:
    AnimatedMesh m_Mesh{ 0 };
    Motion m_Motion{ 0,false };

    State m_State{ Move };
    BoidParamater m_Param;
    BoidsController* m_Parent{ nullptr };

    GSvector3 m_Velocity{ GSvector3::zero() };

    GSvector3 m_BoidVector{ GSvector3::zero() };

    float m_StateTimer{ 0.0f };

    std::weak_ptr<Actor> m_AttackTarget;
    bool m_IsTogether{ false };
};

#endif
