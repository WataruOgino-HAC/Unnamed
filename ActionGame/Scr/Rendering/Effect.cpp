#include "Effect.h"

#include"GSeffect.h"

GSuint Effect::Play(EffectID _id, const GSmatrix4& _mat)
{
    return gsPlayEffectEx(_id, &_mat);
}

GSuint Effect::Play(EffectID _id, const GSvector3& _pos, const GSquaternion& _rot, const GSvector3& _scale)
{
    return Play(_id, GSmatrix4::TRS(_pos, _rot, _scale));
}

GSuint Effect::Play(EffectID _id, const GStransform* _transform, const GSmatrix4& _local)
{
    return Play(_id, GSmatrix4{ _local * _transform->localToWorldMatrix() });
}

GSuint Effect::Play(EffectID _id, const GStransform* _transform)
{
    return Play(_id, _transform->localToWorldMatrix());
}

GSuint Effect::Play(EffectID _id, const GStransform* _transform, const GSvector3& _pos, const GSquaternion& _rot, const GSvector3& _scale)
{
    return Play(_id, _transform, GSmatrix4::TRS(_pos, _rot, _scale));
}

GSuint Effect::Play(EffectID _id, const GStransform* _transform, const GSvector3& _pos, const GSquaternion& _rot, const float& _scale)
{
    return Play(_id, _transform, _pos, _rot, GSvector3::one() * _scale);
}

GSuint Effect::Play(EffectID _id, const GStransform* _transform, const GSvector3& _pos, const GSvector3& _rot, const GSvector3& _scale)
{
    return Play(_id, _transform, _pos, GSquaternion::euler(_rot), _scale);
}

GSuint Effect::Play(EffectID _id, const GStransform* _transform, const GSvector3& _pos, const GSvector3& _rot, const float& _scale)
{
    return Play(_id, _transform, _pos, _rot, GSvector3::one() * _scale);
}

GSuint Effect::Play(EffectID _id, const GSvector3& _pos)
{
    return gsPlayEffect(_id, &_pos);
}

void Effect::Color(EffectID _id, const GScolor& _color)
{
    gsSetEffectColor(_id, &_color);
}

void Effect::Transform(GSuint _id, const GSmatrix4& _mat)
{
    gsSetEffectMatrix(_id, &_mat);
}

void Effect::Transform(GSuint _id, const GStransform* _transform)
{
    Transform(_id, _transform->localToWorldMatrix());
}

void Effect::Transform(GSuint _id, const GStransform* _transform, const GSmatrix4& _mat)
{
    Transform(_id, _mat * _transform->localToWorldMatrix());
}

void Effect::Transform(GSuint _id, const GStransform* _transform, const GSvector3& _pos, const GSquaternion& _rot, const GSvector3& _scale)
{
    Transform(_id, _transform, GSmatrix4::TRS(_pos, _rot, _scale));
}

void Effect::Transform(GSuint _id, const GSvector3& _pos, const GSquaternion& _rot, const GSvector3& _scale)
{
    Transform(_id, GSmatrix4::TRS(_pos, _rot, _scale));
}
