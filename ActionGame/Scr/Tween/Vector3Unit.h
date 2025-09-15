#ifndef VECTOR3_UNIT_H_
#define VECTOR3_UNIT_H_

#include "TweenUnit.h"

class Vector3Unit : public TweenUnit {
public:
    Vector3Unit(const GSvector3& from, const GSvector3& to,
        float duration, std::function<void(const GSvector3&)> update_func);

    virtual void OnUpdate(float progress) override;

private:
    GSvector3 from_; 
    GSvector3 to_; 
    std::function<void(GSvector3)> update_func_; 
};
#endif
