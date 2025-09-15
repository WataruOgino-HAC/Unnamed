#ifndef PLAYER_H_
#define PLAYER_H_

#include"Actor/Actor.h"

#include"GameManager.h"
#include"InputController.h"

#include"PlayerAnimation.h"

#include"Rendering/AnimatedMesh.h"

#include"Action/ActionManager.h"

class Player :public Actor {
private:
    enum State
    {
        Spawn,
        Move,
        Damage,
        Dead,
    };
public:
    Player(IWorld* world, const GSvector3 position);
    virtual ~Player()override;

    virtual void load()override;
    virtual void start()override;
    virtual void update(float delta_time)override;
    virtual void draw()const override;
    //virtual void draw_shadow_map()const override;

    virtual void react(Actor& _other)override;
    virtual void OnHeal(float _addLife)override;

private:
    void UpdateState(float delta_time);

    void UpdateSpawn(float delta_time);

    void MoveUpdate(float delta_time);

    void DamageUpdate(float delta_time);
    void DeathUpdate(float delta_time);

    virtual void OnDamage(float _damage, Actor& _other)override;

public:
    void SetAttackCollider(SeveralSphere& _collide);

    bool IsGetAction(const std::string _name)const;

private:
    void UpdateGUI(float delta_time);

    void ChangeState(State _state, Motion _motion);
    virtual void ChangeMotion(Motion _motion);
    virtual void ChangeMotion(GSuint _motion, bool _loop);
    void FieldCollide();

private:
    GameManager* m_GameManager{ GameManager::GetInstance() };
    InputController& m_Input{ GameManager::GetInput() };

    AnimatedMesh m_Mesh{ 0 };
    Motion m_Motion{ 0,true };
    float m_StateTimer{ 0.0f };

    State m_State{ Move };

    ActionManager* m_ActionManager{ nullptr };

    const float M_MoveVelocity{ 8.0f };

    bool m_IsInvisible{ false };
    float m_InvisibleTimer{ 0.0f };

    bool m_IsEnable{ true };
    const float M_DeadTime{ 2.0f * 60.0f };

    bool m_IsUnDead{ false };

    float m_SparkTimer{ 0.0f };
    const float M_SparkTime{ 0.25f };

    bool m_IsSmoke{ false };
    GSuint m_Smoke{ 0 };

    bool m_IsLanding{ true };
};

#endif
