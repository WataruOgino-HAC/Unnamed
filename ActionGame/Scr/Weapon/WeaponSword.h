#ifndef WEAPON_SWORD_H_
#define WEAPON_SWORD_H_

#include"Weapon/Weapon.h"

class WeaponSword :public Weapon {
public:
    WeaponSword(IWorld* _world, const GSvector3 _position);

    virtual void update(float delta_time)override;
private:
    virtual void SetAction(ActionManager* _manager, AnimatedMesh* _mesh, Motion*_motion)override;
};

#endif
