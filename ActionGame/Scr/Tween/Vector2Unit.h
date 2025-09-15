#ifndef VECTOR2_UNIT_H_
#define VECTOR2_UNIT_H_

#include"Tween.h"

class Vector2Unit :public TweenUnit {
public:
    Vector2Unit(const GSvector2& from, const GSvector2& to,
        float duration, std::function<void(const GSvector2&)>update_func);

    virtual void OnUpdate(float progress)override;

private:
    GSvector2
        from_,
        to_;
    std::function<void(GSvector2)>update_func_;
};

#endif
