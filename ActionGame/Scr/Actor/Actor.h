#ifndef ACTOR_H_
#define ACTOR_H_

#include<gslib.h>
#include<GStransform.h>
#include<string>
#include"pActor.h"
#include"Collision/BoundingSpher.h"
#include"Collision/SeveralSphere.h"

class IWorld;

class Actor :public std::enable_shared_from_this<Actor> {
public:
    Actor() = default;
    virtual ~Actor() = default;

    pActor ptr();
    std::shared_ptr<const Actor>ptr()const;

    virtual void load();
    virtual void start();
    virtual void update(float delta_time);
    virtual void late_update(float delta_time);

    virtual void draw() const;
    virtual void draw_shadow_map()const;
    virtual void draw_transparent()const;
    virtual void late_draw()const;
    virtual void draw_gui()const;

    virtual void end();

    virtual bool is_enable();
    virtual void is_enable(bool _flag);
    virtual void react(Actor& other);
    virtual void react(Actor& other, int num_, GSvector3 center);

    virtual void handle_message(const std::string& message, void* param);

    void collide(Actor& other);

    void die();

    virtual bool is_collide(const Actor& other)const;
    virtual bool is_collide(const Actor& other, GSvector3* _center)const;
    virtual bool is_collide(const Actor& other, int* _colliderNum, GSvector3* _center)const;
    virtual bool is_collide(const Actor& other, int* _colliderNum, int* _otherNum, GSvector3* _center)const;

    bool is_dead()const;

    const std::string& name()const;

    const std::string& tag()const;
    const std::vector<std::string>& tags()const;
    const std::string tag(int _num)const;
    const bool eachTag(std::string _tag)const;

    const GStransform& transform()const;
    GStransform& transform();

    GSvector3 velocity()const;

    virtual SeveralSphere collider()const;
    SeveralSphere& GetCollider();
    virtual BoundingSphere collider(int i)const;

    const float& GetLife()const;
    const float& MaxLife()const;
    virtual void OnHeal(float _AddLife);

    float Damage()const;
    virtual void OnDamageF(float _damage);
    virtual void OnDamageA(Actor& _other);
    virtual void OnDamage(float _damage, Actor& _other);

public:
    Actor(const Actor& other) = delete;
    Actor& operator=(const Actor&) = delete;

protected:
    virtual void GravityUpdate(float delta_time);

protected:
    IWorld* m_World{ nullptr };

    std::string tag_{ "" };
    std::vector<std::string> m_SubTag{};
    std::string name_{ "" };

    GStransform transform_;

    GSvector3 m_Velocity{ 0.0f,0.0f,0.0f };

    bool enable_collider_{ true };

    SeveralSphere collider_;

    bool dead_{ false };

    float m_Life{ 6.0f };
    float m_MaxLife{ m_Life };

    float m_Damage{ 2.0f };

    float m_Gravity{ 0.0f };
    const float M_MaxGravity{ 32.0f };
    const float M_GravityTime{ M_MaxGravity / 2.0f };
};

#endif
