#include "AnimatedMesh.h"
#include <cmath>
#include <algorithm>
#include<GStransform.h>

#include"InstancingManager.h"

// lerp time
const GSfloat DefaultLerpTime{ 10.0f };
InstancingManager* AnimatedMesh::m_InstancingManager{ InstancingManager::Get() };

AnimatedMesh::AnimatedMesh(GSuint skinned_mesh_id, GSuint motion, bool loop, GSuint layer_count, GSuint num_bones) :
    AnimatedMesh(
        skinned_mesh_id, skinned_mesh_id, skinned_mesh_id, // mesh, skeleton, animation
        motion, loop, layer_count, num_bones
    ) // 委譲コンストラクタ
{
}

AnimatedMesh::AnimatedMesh(GSuint mesh_id, GSuint skeleton_id, GSuint animation_id, GSuint motion, bool loop, GSuint layer_count, GSuint bone_count) :
    mesh_id_{ mesh_id }, skeleton_id_{ skeleton_id },
    transform_{ GS_MATRIX4_IDENTITY },
    animation_layers_(layer_count, { animation_id, motion, loop }), // ()で初期化
    layer_indices_(bone_count, 0), // ()で初期化
    local_bone_matrices_(bone_count, GS_MATRIX4_IDENTITY), // ()で初期化
    control_bone_matrices_(bone_count, GS_MATRIX4_IDENTITY), // ()で初期化
    bone_matrices_(bone_count, GS_MATRIX4_IDENTITY) // ()で初期化
{
}

void AnimatedMesh::CreateBuffer(GSuint _shader, GSuint _maxSize)
{
    m_InstancingManager->CreateStrageBuffer(mesh_id(), m_Instancing.get(), _shader, _maxSize);    
}

void AnimatedMesh::set_layer_indices(GSuint layer, const GSuint layer_bones[], GSuint layer_bones_count)
{
    for (GSuint i = 0; i < layer_bones_count; ++i)
    {
        const GSuint bone = layer_bones[i];
        layer_indices_[bone] = layer;
    }
}

void AnimatedMesh::update(float delta_time)
{
    update(delta_time, 1.0f);
}

void AnimatedMesh::update(float delta_time, float rate)
{
    for (auto& animation_layer : animation_layers_)
    {
        animation_layer.update(delta_time, rate);
    }
}

void AnimatedMesh::update(float delta_time, std::vector<float> rates)
{
    if (animation_layers_.size() == rates.size()) {
        for (int i = 0; i < animation_layers_.size(); i++)
            animation_layers_[i].update(delta_time, rates[i]);
    }
    else
        update(delta_time);
}

void AnimatedMesh::draw() const
{
    gsDisable(GS_CALC_SKELETON);
    // skeleton bind
    gsBindSkeleton(skeleton_id_);
    // animation bind
    gsSetMatrixSkeleton(bone_matrices_.data());

    glPushMatrix();
    glMultMatrixf(transform_);
    gsDrawMesh(mesh_id_);
    glPopMatrix();

    gsEnable(GS_CALC_SKELETON);
}

void AnimatedMesh::drawInstancing(GSuint _shader) const
{
    m_InstancingManager->UpdateStrageBuffer(mesh_id(), m_Instancing.get(), _shader);
}

void AnimatedMesh::change_motion(GSuint motion, bool loop)
{
    for (auto& animation_layer : animation_layers_)
    {
        animation_layer.change_motion(motion, loop);
    }
}

void AnimatedMesh::change_motion(Motion _motion)
{
    change_motion(_motion.ID, _motion.Loop);
}

void AnimatedMesh::change_layered_motion(GSuint layer, GSuint motion, bool loop)
{
    animation_layers_[layer].change_motion(motion, loop);
}

void AnimatedMesh::change_motion_nolerp(GSuint motion, bool loop)
{
    for (auto& animation_layer : animation_layers_)
    {
        animation_layer.change_motion_nolerp(motion, loop);
    }
}

void AnimatedMesh::change_layered_motion_nolerp(GSuint layer, GSuint motion, bool loop)
{
    animation_layers_[layer].change_motion_nolerp(motion, loop);
}

void AnimatedMesh::transform(const GSmatrix4& matrix)
{
    transform_ = matrix;

    const GSuint skeleton_bones = skeleton_bones_count();
    for (GSuint bone = 0; bone < skeleton_bones; ++bone)
    {
        const GSuint layer = layer_indices_[bone];
        local_bone_matrices_[bone] = animation_layers_[layer].local_bone_matrix(bone);

        local_bone_matrices_[bone] *= control_bone_matrices_[bone];
    }

    gsBindSkeleton(skeleton_id_);

    gsCalculateSkeleton(&matrix, local_bone_matrices_.data(), bone_matrices_.data());
    gsCalculateSkinTransform(bone_matrices_.data(), m_Instancing->data.matrices);
    m_Instancing->isDrawn = false;

    gsCalculateSkeleton(NULL, local_bone_matrices_.data(), bone_matrices_.data());
}

bool AnimatedMesh::is_end_motion(GSuint layer) const
{
    return animation_layers_[layer].is_end_motion();
}

float AnimatedMesh::motion_time(GSuint layer) const
{
    return animation_layers_[layer].motion_time();
}

void AnimatedMesh::motion_time(float time)
{
    for (auto& animation_layer : animation_layers_)
    {
        animation_layer.motion_time(time);
    }
}

void AnimatedMesh::layered_motion_time(GSuint layer, float time)
{
    animation_layers_[layer].motion_time(time);
}

float AnimatedMesh::motion_end_time(GSuint layer) const
{
    return animation_layers_[layer].motion_end_time();
}

float AnimatedMesh::motion_end_time(GSuint _motion, GSuint _layer) const
{
    return animation_layers_[_layer].motion_end_time(_motion);
}

GSmatrix4 AnimatedMesh::bone_matrix(int bone_no) const
{
    return bone_matrices_[bone_no] * transform_;
}

GSuint AnimatedMesh::bone_count(GSuint layer) const
{
    return animation_layers_[layer].bone_count();
}

float AnimatedMesh::motion_speed_rate(GSuint layer) const
{
    return animation_layers_[layer].motion_speed_rate();
}

float AnimatedMesh::skeleton_bones_count() const
{
    return gsGetSkeletonNumBones(skeleton_id_);
}

const std::vector<GSmatrix4>& AnimatedMesh::bone_matrices() const
{
    return bone_matrices_;
}

const GSmatrix4& AnimatedMesh::bone_matrices(int boneNum) const
{
    if (boneNum >= bone_matrices_.size())boneNum = 0;
    return bone_matrices_[boneNum];
}

std::vector<GSmatrix4>& AnimatedMesh::GetControlBone()
{
    return control_bone_matrices_;
}

GSmatrix4& AnimatedMesh::GetControlBone(int _boneNum)
{
    if (_boneNum >= control_bone_matrices_.size())_boneNum = 0;
    return control_bone_matrices_[_boneNum];
}

BufferData* AnimatedMesh::Buffer() const
{
    return m_Instancing.get();
}

InstancingData* AnimatedMesh::Instancing() const
{
    return &m_Instancing->data;
}

GSuint AnimatedMesh::mesh_id() const
{
    return mesh_id_;
}

GSuint AnimatedMesh::skeleton_id() const
{
    return skeleton_id_;
}

const GSmatrix4& AnimatedMesh::transform() const
{
    return transform_;
}

void AnimatedMesh::apply_root_motion(GStransform& transform)
{
    apply_root_motion(transform, 0);
}

void AnimatedMesh::apply_root_motion(GStransform& transform, GSuint layer)
{
    animation_layers_[layer].apply_root_motion(transform);
}

void AnimatedMesh::SetLerpTime(float time)
{
    for (auto& animation_layer : animation_layers_)
    {
        animation_layer.SetLerpTime(time);
    }
}

void AnimatedMesh::SetLayeredLerpTime(GSuint layer, float time)
{
    animation_layers_[layer].SetLerpTime(time);
}

float AnimatedMesh::GetLerpTime(GSuint layer) const
{
    return animation_layers_[layer].GetLerpTime();
}

void AnimatedMesh::add_event(GSuint layer, GSuint motion, GSfloat time, std::function<void()> callback, std::string _name)
{
    animation_layers_[layer].add_event(motion, time, callback, _name);
}

void AnimatedMesh::delete_event(GSuint motion)
{
    for (auto& layer : animation_layers_) {
        layer.delete_envent(motion);
    }
}

void AnimatedMesh::delete_event(std::string _naem)
{
    for (auto& layer : animation_layers_) {
        layer.delete_envent(_naem);
    }
}

AnimatedMesh::AnimationLayer::AnimationLayer(GSuint animation_id, GSuint motion, bool loop) :
    animation_id_{ animation_id }, motion_{ motion }, motion_loop_{ loop },
    motion_timer_{ 0.0f }, prev_timer_{ 0.0f }, motion_speed_rate_{ 1.0f },
    prev_motion_{ motion }, prev_motion_timer_{ 0.0f },
    lerp_timer_{ DefaultLerpTime }, lerp_time_{ DefaultLerpTime }, lerp_rate_{ 1.0f },
    events_{ /* empty */ }
{
}

void AnimatedMesh::AnimationLayer::update(float delta_time, float rate)
{
    // previous timer
    prev_timer_ = motion_timer_;
    // motion speed rate
    motion_speed_rate_ = rate;

    // update motion timer
    motion_timer_ += rate * delta_time;

    if (motion_loop_)
    {
        // loop motion
        motion_timer_ = std::fmod(motion_timer_, motion_end_time());
    }
    else
    {
        motion_timer_ = std::min(motion_timer_, motion_end_time() - 1.0f);
    }
    lerp_timer_ = std::min(lerp_timer_ + delta_time, lerp_time_);
    lerp_rate_ = (lerp_timer_ / lerp_time_);

    // イベントの処理

    // モーションがループしたかどうか
    // 現在の時間が1フレーム前の時間より小さい場合は、ループしたと判断できる
    bool looped = motion_timer_ < prev_timer_;
    // 全イベントをチェックし、必要であればイベントを発行する
    for (const auto& event : events_)
    {
        // 現在のモーションがイベント対象のモーションでなければ、何もしない
        if (event->motion_ != motion_) continue;
        if (looped)
        {
            if (prev_timer_ < event->time_ || event->time_ <= motion_timer_)
            {
                event->callback_(); // コールバック処理を呼び出す
            }
        }
        else
        {
            if (prev_timer_ < event->time_ && event->time_ <= motion_timer_)
            {
                event->callback_(); // コールバック処理を呼び出す
            }
        }
    }

}

void AnimatedMesh::AnimationLayer::change_motion(GSuint motion, bool loop)
{
    if (motion_ == motion)return;

    if (lerp_timer_ > (lerp_time_ * 0.5f))
    {
        // keep number & time
        prev_motion_ = motion_;
        prev_motion_timer_ = motion_timer_;
        // reset lerp time
        lerp_timer_ = 0.0f;
        lerp_rate_ = 0.0f;
    }

    // change motion
    motion_ = motion;
    // reset timer
    motion_timer_ = 0.0f;
    // set flag
    motion_loop_ = loop;

    prev_timer_ = 0.0f;
}

void AnimatedMesh::AnimationLayer::change_motion_nolerp(GSuint motion, bool loop)
{
    if (motion_ == motion)return;

    // keep number & time
    prev_motion_ = motion_;
    prev_motion_timer_ = motion_timer_;
    // end of lerp time
    lerp_timer_ = lerp_time_;
    lerp_rate_ = 1.0f;

    // change motion
    motion_ = motion;
    // reset timer
    motion_timer_ = 0.0f;
    // set flag
    motion_loop_ = loop;

}

bool AnimatedMesh::AnimationLayer::is_end_motion() const
{
    if (motion_loop_)return false;
    return motion_timer_ >= (motion_end_time() - 1.0f);
}

float AnimatedMesh::AnimationLayer::motion_time() const
{
    return motion_timer_;
}

void AnimatedMesh::AnimationLayer::motion_time(float time)
{
    motion_timer_ = time;
}

float AnimatedMesh::AnimationLayer::motion_end_time() const
{
    return motion_end_time(motion_);
}

float AnimatedMesh::AnimationLayer::motion_end_time(GSuint _motion) const
{
    return gsGetEndAnimationTime(animation_id_, _motion);
}

GSmatrix4 AnimatedMesh::AnimationLayer::local_bone_matrix(int bone_no) const
{
    GSmatrix4 result;
    // ボーンごとのローカル変換行列を計算
    gsCalculateBoneAnimationLerp(
        animation_id_, prev_motion_, prev_motion_timer_,
        animation_id_, motion_, motion_timer_,
        bone_no,
        lerp_rate_,
        &result
    );
    return result;

}

GSuint AnimatedMesh::AnimationLayer::bone_count() const
{
    return gsGetAnimationNumBones(animation_id_, motion_);
}

float AnimatedMesh::AnimationLayer::motion_speed_rate() const
{
    return motion_speed_rate_;
}

void AnimatedMesh::AnimationLayer::apply_root_motion(GStransform& transform)
{
    GSvector3 velocity;
    GSquaternion rotation;
    gsGetAnimationKeyFrameDelta(
        animation_id_, motion_, 0,
        motion_timer_, prev_timer_,
        &rotation, &velocity);

    transform.rotate(rotation);
    GSvector3 scale = transform.localScale();
    transform.translate(GSvector3::scale(velocity, scale));
}

void AnimatedMesh::AnimationLayer::add_event(GSuint motion, GSfloat time, std::function<void()> callback, std::string _name)
{
    events_.emplace_back(std::make_unique<AnimationEvent>(motion, time, callback, _name));
}

void AnimatedMesh::AnimationLayer::delete_envent(GSuint _motion)
{
    for (auto i = events_.begin(); i != events_.end();) {
        if ((*i).get()->motion_ == _motion) {
            i = events_.erase(i);
        }
        else {
            ++i;
        }
    }
}

void AnimatedMesh::AnimationLayer::delete_envent(std::string _name)
{
    if (_name == "")return;
    for (auto i = events_.begin(); i != events_.end();) {
        if ((*i).get()->name_ == _name) {
            i = events_.erase(i);
        }
        else {
            ++i;
        }
    }
}

void AnimatedMesh::AnimationLayer::SetLerpTime(float time)
{
    lerp_time_ = time;
}

float AnimatedMesh::AnimationLayer::GetLerpTime() const
{
    return lerp_time_;
}

AnimatedMesh::AnimationLayer::AnimationLayer(const AnimationLayer& other) :
    animation_id_{ other.animation_id_ },
    motion_{ other.motion_ },
    motion_timer_{ other.motion_timer_ },
    motion_loop_{ other.motion_loop_ },
    motion_speed_rate_{ other.motion_speed_rate_ },
    prev_motion_{ other.prev_motion_ },
    prev_motion_timer_{ other.prev_motion_timer_ },
    lerp_timer_{ other.lerp_timer_ },
    lerp_time_{ other.lerp_time_ },
    lerp_rate_{ other.lerp_rate_ }
{
    // unique_ptrなので手書きでディープコピーしなくてはならない...
    size_t size = other.events_.size();
    if (size <= 0) return;

    events_.reserve(size);
    for (const auto& e : other.events_)
    {
        add_event(e->motion_, e->time_, e->callback_);
    }

}
