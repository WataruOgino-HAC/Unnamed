#ifndef ATTACK_COLLIDER_H_
#define ATTACK_COLLIDER_H_

#include"Actor/Actor.h"

class AttackCollider :public Actor {
public:
    AttackCollider(IWorld* world, const GStransform _owner, const SeveralSphere& collider,
        const std::string& tag, const std::string& name, const std::string& owner_tag = "",
        float lifespan = 1.0f, float delay = 0.0f,float _damage=0.0f);
    AttackCollider(IWorld* world, const SeveralSphere& collider,
        const std::string& tag, const std::string& name, const std::string& owner_tag = "",
        float lifespan = 1.0f, float delay = 0.0f, float _damage = 0.0f);

    virtual void update(float delta_time)override;
    virtual void draw()const override;
    virtual void react(Actor& other)override;

    Sphere& GetCollider(int _num);

    Actor* GetReactActor()const;

private:
    std::string owner_tag_;
    float lifespan_timer_;
    float delay_timer_;
};

#endif
