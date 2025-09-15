#include "SeveralSphere.h"

#include"Line.h"
#include"Ray.h"

SeveralSphere::SeveralSphere(Sphere _onerCollider, Spheres colliders)
{
    m_Colliders.clear();
    m_Colliders.push_back(_onerCollider);
    for (const auto& c : colliders)m_Colliders.push_back(c);
}

SeveralSphere::SeveralSphere(Spheres colliders)
{
    m_Colliders.clear();
    for (const auto& c : colliders)m_Colliders.push_back(c);
}

SeveralSphere::~SeveralSphere()
{
    m_Colliders.clear();
}

SeveralSphere SeveralSphere::translate(const GSvector3& position) const
{
    return transform(GSmatrix4::TRS(position, GSquaternion::identity(), GSvector3::one()));
}

SeveralSphere SeveralSphere::transform(const GSmatrix4& matrix) const
{
    SeveralSphere c_{ *this }; c_.m_Colliders.clear();

    for (const auto& s_ : m_Colliders) {
        BoundingSphere c{ s_.radius * matrix.getScale().y,matrix.transform(s_.center) };
        c_.PushBack(c);
    }

    return c_;
}

bool SeveralSphere::intersects(const SeveralSphere& other) const
{
    return intersects(other, nullptr, nullptr, nullptr);
}

bool SeveralSphere::intersects(const SeveralSphere& other, GSvector3* _center)const
{
    return intersects(other, nullptr, nullptr, _center);
}

bool SeveralSphere::intersects(const SeveralSphere& other, int* _colliderNum, GSvector3* _center) const
{
    return intersects(other, nullptr, nullptr, _center);
}

bool SeveralSphere::intersects(const SeveralSphere& other, int* _colliderNum, int* _otherNum, GSvector3* _center) const
{
    const auto& a_{ m_Colliders };
    const auto& b_{ other.Get() };

    if (gsCollisionSphereAndSphere(&a_[0].center, a_[0].radius, &b_[0].center, b_[0].radius) ||!IsHaveLeader())
    {
        return (IsSimple() && other.IsSimple()) ? true : intersects_inner(other, _colliderNum, _otherNum, _center);
    }

    return false;
}

bool SeveralSphere::intersects(const Line& other, GSvector3* _center)
{
    const auto& s_{ m_Colliders };

    if (gsCollisionSphereAndLine(
        &s_[0].center, s_[0].radius, &other.start, &other.end, nullptr) == GS_FALSE)
    {
        return false;
    }

    const int aSize{ s_.size() == 1 ? 0 : 1 };

    for (int i = aSize; i < s_.size(); ++i) {
        const auto& s1_{ m_Colliders[i] };

        if (gsCollisionSphereAndLine(
            &s1_.center, s1_.radius, &other.start, &other.end, _center))
        {
            return true;
        }
    }
    return false;
}

void SeveralSphere::draw() const
{
    const BoundingSphere& s{ m_Colliders[0] };

    glPushMatrix(); {
        glTranslatef(s.center.x, s.center.y, s.center.z);
        glutWireSphere(s.radius, 16, 16);
    }glPopMatrix();
}

void SeveralSphere::draw(int _num) const
{
    if (m_Colliders.size() <= _num)return;

    const BoundingSphere& s{ m_Colliders[_num] };

    glPushMatrix(); {
        glTranslatef(s.center.x, s.center.y, s.center.z);
        glutWireSphere(s.radius, 16, 16);
    }glPopMatrix();
}

void SeveralSphere::drawEx() const
{
    const int start_{ (m_Colliders.size() == 1 || IsSimple()) ? 0 : 1 };
    const unsigned int size_{ IsSimple() ? 1 : m_Colliders.size() };

    for (int i = start_; i < size_; ++i) {
        const BoundingSphere& s{ m_Colliders[i] };

        glPushMatrix(); {
            glTranslatef(s.center.x, s.center.y, s.center.z);
            glutWireSphere(s.radius, 16, 16);
        }glPopMatrix();
    }
}

void SeveralSphere::drawAll() const
{
    for (int i = 0; i < m_Colliders.size(); ++i) {
        const BoundingSphere& s{ m_Colliders[i] };

        glPushMatrix(); {
            glTranslatef(s.center.x, s.center.y, s.center.z);
            glutWireSphere(s.radius, 16, 16);
        }glPopMatrix();
    }
}

float SeveralSphere::GetRadius() const
{
    return m_Colliders[0].radius;
}

void SeveralSphere::PushBack(BoundingSphere other)
{
    m_Colliders.push_back(other);
}

void SeveralSphere::PopBack()
{
    m_Colliders.pop_back();
}

Spheres& SeveralSphere::Get()
{
    return  m_Colliders;
}

const Spheres& SeveralSphere::Get() const
{
    return m_Colliders;
}

BoundingSphere& SeveralSphere::Get(const int i)
{
    if (m_Colliders.size() <= i)return m_Colliders[0];

    return m_Colliders[i];
}

const BoundingSphere& SeveralSphere::Get(const int i) const
{
    if (m_Colliders.size() <= i)return m_Colliders[0];

    return m_Colliders[i];
}

Sphere& SeveralSphere::End()
{
    return m_Colliders.back();
}

bool SeveralSphere::IsSimple() const
{
    return m_IsSimple || (m_Colliders.size() <= 1);
}

void SeveralSphere::IsSimple(bool _flag)
{
    m_IsSimple = _flag;
}

bool SeveralSphere::IsHaveLeader() const
{
    return m_IsHaveLeader;
}

void SeveralSphere::IsHaveLeader(bool _flag)
{
    m_IsHaveLeader = _flag;
}

SeveralSphere SeveralSphere::operator=(BoundingSphere other)
{
    m_Colliders.clear();
    m_Colliders.push_back(other);

    return m_Colliders;
}

SeveralSphere SeveralSphere::operator=(std::vector<float> _radius)
{
    m_Colliders.clear();
    for (auto r : _radius)m_Colliders.push_back(r);

    return m_Colliders;
}

SeveralSphere SeveralSphere::operator+=(BoundingSphere other)
{
    m_Colliders.push_back(other);

    return m_Colliders;
}

SeveralSphere SeveralSphere::operator+=(SeveralSphere other)
{
    for (const auto& s : other.Get())
        m_Colliders.push_back(s);

    return m_Colliders;
}

bool SeveralSphere::intersects_inner(const SeveralSphere& other, int* _colliderNum, int* _otherNum, GSvector3* _center) const
{
    const int aBegin{ (m_Colliders.size() <= 2 || IsSimple() || !IsHaveLeader()) ? 0 : 1 };
    const unsigned int aSize{ (IsSimple() && IsHaveLeader()) ? 1 : m_Colliders.size() };
    const int bBegin{ (other.Get().size() <= 2 || other.IsSimple() || !IsHaveLeader()) ? 0 : 1 };
    const unsigned int bSize{ (other.IsSimple() && IsHaveLeader()) ? 1 : other.Get().size() };

    for (int i = aBegin; i < aSize; ++i) {
        const auto& s1_{ m_Colliders[i] };

        for (int j = bBegin; j < bSize; ++j) {
            const auto& s2_{ other.Get()[j] };

            if (collide(s1_, s2_, _center)) {
                if (_colliderNum != nullptr)(*_colliderNum) = i;
                if (_otherNum != nullptr)(*_otherNum) = j;

                return true;
            }
        }
    }
    return false;
}

bool SeveralSphere::collide(const Sphere& _sphere, const Sphere& other, GSvector3* _center) const
{
    if (gsCollisionSphereAndSphere(&_sphere.center, _sphere.radius, &other.center, other.radius) == GS_TRUE) {
        if (_center != nullptr) {
            const float length{ _sphere.radius + other.radius };
            const GSvector3 vector_{ (_sphere.center - other.center).normalized() };
            const GSvector3 position_{ other.center + vector_ * length };

            _center->x = position_.x;
            _center->y = position_.y;
            _center->z = position_.z;
        }

        return true;
    }
    return false;
}
