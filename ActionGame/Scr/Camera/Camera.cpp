#include "Camera.h"

Camera::Camera(IWorld* world)
{
    m_World = world;
    name_ = "Camera";
    tag_ = "CameraTag";
}

void Camera::draw() const
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(
        0.0f, 0.0f, 200.0f,
        0.0f, 0.0f, 000.0f,
        0.0f, 1.0f, 000.0f
    );
}

void Camera::GetViewMatrix(GSmatrix4& mat)const
{
}

void Camera::GetProjectionMatrix(GSmatrix4& mat)const
{
}
