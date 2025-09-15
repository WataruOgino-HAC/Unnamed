#ifndef SWORD_H_
#define SWORD_H_

#include"Action.h"

#include"Weapon/Weapon.h"

class Sword :public Action {
private:
    enum Mode {
        Normal,
        Greate,
    };

public:
    Sword(IWorld* _world, Weapon* _weapon, Motion* _motion, AnimatedMesh* _mesh);

    virtual void Start()override;
    virtual void Update(float delta_time)override;

    virtual void Reset()override;

    virtual void Open()override;
    virtual void Close()override;

private:
    const int MotionCount(Mode _mode)const;
    const int MotionCount()const;
    const float Damage(int _motion)const;
    void SetAttack(int _motin);
    const float InputFlame(unsigned int _motion)const;

    bool IsIdle()const;

    virtual void OnBrake()override;

private:
    Weapon* m_Sword{ nullptr };
    GStransform* m_Transform{ nullptr };

    Mode m_Mode{ Normal };

    GSvector3 m_MotionVec{ GSvector3::zero() };

    using vector2f = std::vector<std::vector<float>>;

    const std::vector<int> M_MotionCount{
        4,4,1
    };
    const vector2f  m_InputFlame{
        {40,40,40,40 ,30},
        {40,40,40,40,30},
    };
    const vector2f m_Damages{
        {3.0f,3.0f,6.0f,8.0f,10},
        {2.0f,3.0f,3.0f,6.0f,2.0f},
    };
    const vector2f m_AttackDelay{
        {0.3f,0.5f,0.5f,0.6f,1.0f},
        {0.2f,0.1f,0.1f,0.2f,0.3f},
    };
};

#endif
