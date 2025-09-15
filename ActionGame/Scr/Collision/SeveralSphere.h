#ifndef SEVERAL_SPHERE_H_
#define SEVERAL_SPHERE_H_

#include"BoundingSpher.h"

#include<vector>

class Line;
class Ray;

using Sphere = BoundingSphere;
using Spheres = std::vector<Sphere>;

class SeveralSphere {
public:
    SeveralSphere(Sphere _onerCollider = Sphere(), Spheres colliders = { Sphere() });
    SeveralSphere(Spheres colliders);
    ~SeveralSphere();

    SeveralSphere translate(const GSvector3& position)const;
    SeveralSphere transform(const GSmatrix4& matrix)const;
    virtual bool intersects(const SeveralSphere& other)const;
    virtual bool intersects(const SeveralSphere& other, GSvector3* _center)const;
    virtual bool intersects(const SeveralSphere& other, int* _colliderNum, GSvector3* _center)const;
    virtual bool intersects(const SeveralSphere& other, int* _colliderNum, int* _otherNum, GSvector3* _center)const;
    virtual bool intersects(const Line& other, GSvector3* _center);


    void draw()const;
    void draw(int _num)const;
    void drawEx()const;
    void drawAll()const;

    float GetRadius()const;

    void PushBack(BoundingSphere other);
    void PopBack();

    Spheres& Get();
    const Spheres& Get()const;
    BoundingSphere& Get(const int i);
    const BoundingSphere& Get(const int i)const;

    Sphere& End();

    bool IsSimple()const;
    void IsSimple(bool _flag);

    bool IsHaveLeader()const;
    void IsHaveLeader(bool _flag);

protected:
    bool intersects_inner(const SeveralSphere& other, int* _colliderNum, int* _otherNum, GSvector3* _center)const;

    bool collide(const Sphere& _sphere, const Sphere& other, GSvector3* _center)const;

public:
    SeveralSphere operator=(BoundingSphere other);
    SeveralSphere operator=(std::vector<float> _radius);
    SeveralSphere operator+=(BoundingSphere other);
    SeveralSphere operator+=(SeveralSphere other);

protected:
    Spheres m_Colliders{ Sphere() };
    bool m_IsSimple{ false };
    bool m_IsHaveLeader{ true };
};

#endif
