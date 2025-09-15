#ifndef ATTACK_COLLIDER_IN_BOIDS_H_
#define ATTACK_COLLIDER_IN_BOIDS_H_

#include"Actor/Actor.h"

class BoidsActor;

class AttackColliderInBoids :public Actor {
public:
    AttackColliderInBoids(IWorld* _world, BoidsActor* _owner,
        const SeveralSphere& _collider,
        const std::string& _tag, const std::string& _name,
        float _lifespan = 1.0f, float _delay = 0.0f, float _damage = 0.0f);

    virtual void update(float delat_time)override;
    virtual void draw()const override;
    virtual void react(Actor& other)override;

private:
    BoidsActor* m_Owner{ nullptr };

    float m_LifeSpanTimer{ 0.0f };
    float m_DelayTamer{ 0.0f };
};

#endif
