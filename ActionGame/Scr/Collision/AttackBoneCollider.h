#ifndef ATTACK_BONE_COLLIDER_H_
#define ATTACK_BONE_COLLIDER_H_

#include"Actor/Actor.h"
#include"Rendering/AnimatedMesh.h"

using namespace std;

class AttackBoneCollider :public Actor {
public:
    AttackBoneCollider(IWorld* _world, const GStransform* _ownerTransform,
        vector<float>_radius, AnimatedMesh* _mesh, vector<int>_matrixNum,
        string _name, string _tag, string _ownerTag, vector<string>_otherTag = { "" },
        float _damage = 0.0f, float _delyTime = 0.0f, float _lifeSpan = 1.0f);

    virtual void update(float delta_time)override;
    virtual void draw()const override;
    virtual void react(Actor& other)override;

private:
    vector<string>m_Tags;
    AnimatedMesh* m_Mesh;
    const  GStransform* m_Transform;
    vector<int> m_MatrixNum;

    float m_Time{ 0.0f };
    float m_delayTime{ 0.0f };
};

#endif
