#ifndef CAMERA_H_
#define CAMERA_H_

#include"Actor/Actor.h"

class Camera :public Actor {
public:
    Camera() = default;
    Camera(IWorld* world);

    virtual void draw()const override;

    virtual void GetViewMatrix(GSmatrix4& mat)const;
    virtual void GetProjectionMatrix(GSmatrix4& mat)const;
};

#endif
