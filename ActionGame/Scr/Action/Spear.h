#ifndef SPEAR_H_
#define SPEAR_H_

#include"Action.h"
#include"Weapon/Weapon.h"

class Spear :public Action {
public:
    Spear(IWorld* _world, Weapon* _weapon, Motion* _motion, AnimatedMesh* _mesh);

    virtual void Start()override;
    virtual void Update(float delta_time)override;

    virtual void Reset()override;

    virtual void Open()override;
    virtual void Close()override;

private:
    virtual void OnBrake()override;
    float Damage(unsigned int _motion)const;

private:
    Weapon* m_Spear{ nullptr };
    GStransform* m_Transform{ nullptr };

    GSvector3 m_MotionVec{ GSvector3::zero() };

    const std::vector<float>m_Damage{
         2.0f,1.5f,3.0f,4.0f
    };
};

#endif
