#ifndef PUNCH_H_
#define PUNCH_H_

#include<vector>

#include"Action.h"

class Punch :public Action {
private:
    enum Hand {
        L,
        R,
    };

public:
    Punch(IWorld* _world, Motion* _motion, AnimatedMesh* _mesh);

    virtual void Start()override;
    virtual void Update(float delta_time)override;

    virtual void Reset()override;

private:
    void OnAttackCollider(const int _localMotion);
    void OnAttackCollider(const int _localMotion,const int _motion);

    float ReserveTime(int _motionNum)const;

private:
    const int M_ComboCount{ 6 };
    GSvector3 m_MotionVec{ GSvector3::zero() };

    const std::vector<float>m_ReserveTime{
        0.25f,0.25f,0.25f,0.25f,0.25f,0.25f,0.25f
    };
};

#endif
