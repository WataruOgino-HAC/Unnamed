#ifndef EFFECT_PLAYER_H_
#define EFFECT_PLAYER_H_

#include<gslib.h>
#include<GStransform.h>
#include"Assets.h"

namespace Effect {
    GSuint
        Play(EffectID _id, const GSmatrix4& _mat),
        Play(EffectID _id, const GStransform* _transform),
        Play(EffectID _id, const GStransform* _transform, const GSmatrix4& _local),
        Play(EffectID _id, const GStransform* _transform, const GSvector3& _pos, const GSquaternion& _rot, const GSvector3& _scale),
        Play(EffectID _id, const GStransform* _transform, const GSvector3& _pos, const GSquaternion& _rot, const float& _scale = 1.0f),
        Play(EffectID _id, const GStransform* _transform, const GSvector3& _pos, const GSvector3& _rot, const GSvector3& _scale),
        Play(EffectID _id, const GStransform* _transform, const GSvector3& _pos, const GSvector3& _rot, const float& _scale = 1.0f),
        Play(EffectID _id, const GSvector3& _pos, const GSquaternion& _rot, const GSvector3& _scale),
        Play(EffectID _id, const GSvector3& _pos);

    void Color(EffectID _id, const GScolor& _color);

    void
        Transform(GSuint _id, const GSmatrix4& _mat),
        Transform(GSuint _id, const GStransform* _transform),
        Transform(GSuint _id, const GStransform* _transform, const GSmatrix4& _mat),
        Transform(GSuint _id, const GSvector3& _pos, const GSquaternion& _rot, const GSvector3& _scale),
        Transform(GSuint _id, const GStransform* _transform, const GSvector3& _pos, const GSquaternion& _rot, const GSvector3& _scale);
};

#endif
