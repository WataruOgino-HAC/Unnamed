#ifndef WEAPON_H_
#define WEAPON_H_

#include"Actor/Actor.h"

#include"Rendering/AnimatedMesh.h"

class ActionManager;

class Weapon :public Actor {
protected:
    enum State {
        State_Item,
        State_Stay,
        State_Attack,
        State_Throw
    };

public:
    Weapon() = default;

    virtual void start()override;
    virtual void update(float delta_time)override;
    virtual void draw()const override;

    virtual void react(Actor& _other)override;

public:
    virtual const GSmatrix4& HandLocalMatrix()const;
    virtual void HandLoacalMatrix(const GSmatrix4& _mat);
    virtual void HandTranslate(const GSvector3& _pos);
    virtual void HandTranslateY(const float& _pos);
    virtual const GSvector3 HandTranslate()const;
    virtual void ResetHandTransform();

    virtual void Get(ActionManager* _aManager, AnimatedMesh* _playerMesh, Motion* _motion, const  GSmatrix4* _hand, const GSmatrix4* _Back = nullptr);
    virtual bool IsGotten()const;

    virtual void SetEnable(bool _enable);

    virtual void OnAttack(float _damage);
    virtual void OnAttack(float _damage, float _delay, float _time);
    virtual void OnBack();

    virtual void SetDraw(bool flag_);

    /*void ThrowMatrix(const GSmatrix4& mat);
    GSmatrix4& ThrowMatrix()const;*/

protected:
    virtual void OnDamage(float _damage, Actor& _other)override;

    virtual void BaseUpdate(float delta_time);
    virtual void SetAction(ActionManager* _aManager, AnimatedMesh* _playerMesh, Motion* _motion) = 0;

protected:
    AnimatedMesh m_Mesh{ 0 };
    const GSmatrix4* m_HandBone{ nullptr };
    const GSmatrix4* m_BackBone{ nullptr };

    GSmatrix4 m_HandLocalMatrix;
    GSmatrix4 m_HandSubMatrix{ GS_MATRIX4_IDENTITY };
    GSmatrix4 m_BackLocalMatrix;
    GSmatrix4 m_ThrowMatrix;

    static GStransform* m_Player;
    State m_State{ State_Item };

    bool m_IsDraw{ true };

    float
        m_Delay{ 0.0f },
        m_Time{ 0.5f };

    bool m_IsDuplicate{ false };
    GSuint m_Effect{ 0 };

    float m_BrakeTimer{ 60.0f };
};

#endif
