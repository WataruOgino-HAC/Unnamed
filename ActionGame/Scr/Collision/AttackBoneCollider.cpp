#include "AttackBoneCollider.h"

#include"GameManager.h"

#include<imgui/imgui.h>

AttackBoneCollider::AttackBoneCollider(IWorld* _world, const GStransform* _ownerTransform,
    vector<float> _radius, AnimatedMesh* _mesh, vector<int> _matrixNum,
    string _name, string _tag, string _ownerTag, vector<string> _otherTag,
    float _damage, float _delayTime, float _lifeSpan)
{
    m_World = _world;
    tag_ = _tag;
    name_ = _name;

    m_Tags = { _tag,_ownerTag };
    for (auto _other : _otherTag)m_Tags.push_back(_other);

    collider_ = _radius;

    m_Mesh = _mesh;
    m_MatrixNum = _matrixNum;

    m_Transform = _ownerTransform;

    m_delayTime = _delayTime;
    m_Time = _lifeSpan;

    m_Damage = _damage;

    enable_collider_ = true;
}

void AttackBoneCollider::update(float delta_time)
{
    float deltaTime{ delta_time / 60.0f };

    if (m_delayTime <= 0.0f) {
        // true collider
        enable_collider_ = true;

        // dese
        if (m_Time <= 0.0f) {
            die();
        }
        // update life span
        m_Time -= deltaTime;
    }

    if (m_delayTime > 0.0f)
        enable_collider_ = false;

    //	count down delay timer
    m_delayTime -= deltaTime;

    if (m_MatrixNum.size() == collider().Get().size()) {
        for (int i = 0; i < m_MatrixNum.size(); ++i) {
            if (m_Mesh == nullptr || m_Mesh->bone_count() <= m_MatrixNum[i])continue;
            collider_.Get(i).center = m_Mesh->bone_matrices(m_MatrixNum[i]).position();
        }
    }
    transform().position(m_Transform->position());
    transform().rotation(m_Transform->rotation());
}

void AttackBoneCollider::draw() const
{
#ifdef _DEBUG
    if (enable_collider_)collider().draw();
#endif
}

void AttackBoneCollider::react(Actor& other)
{
    for (auto tag : m_Tags) {
        if (other.eachTag(tag))return;
    }

    other.OnDamageA(other);
    if (other.eachTag("EnemyTag")) {
        float time_{ (m_Damage / other.MaxLife()) * 0.2f };
        GameManager::GetTime().HitStop(0.0f, time_);
    }

    //enable_collider_ = false;
}
