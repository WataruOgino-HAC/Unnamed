#ifndef WEAPON_SPEAR_H_
#define WEAPON_SPEAR_H_

#include"Weapon/Weapon.h"

class WeaponSpear :public Weapon {
public:
    WeaponSpear(IWorld* _world, const GSvector3& _position);

    virtual void update(float delta_time)override;

private:
    virtual void SetAction(ActionManager* _manager, AnimatedMesh* _mesh, Motion* _motion)override;
};

#endif
