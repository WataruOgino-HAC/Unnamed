#ifndef ANIMATED_MESH_H_
#define ANIMATED_MESH_H_

#include <gslib.h>
#include <vector>
#include <memory>
#include "AnimationEvent.h"
#include"InstancingData.h"
#include"InstancingManager.h"

class GStransform;
class IWorld;

struct Motion
{
    Motion() = default;
    Motion(const GSuint _ID, const bool _Loop) {
        ID = _ID; Loop = _Loop;
    }

    GSuint ID{ 0 };
    bool Loop{ true };
};

class AnimatedMesh {
public:
    AnimatedMesh(GSuint skinned_mesh_id, GSuint motion = 0, bool loop = true, GSuint layer_count = 1, GSuint num_bones = 256);
    AnimatedMesh(GSuint mesh_id, GSuint skeleton_id, GSuint animation_id, GSuint motion = 0, bool loop = true, GSuint layer_count = 1, GSuint bone_count = 256);

    void CreateBuffer(GSuint _shader, GSuint _maxSize);

    void set_layer_indices(GSuint layer, const GSuint layer_bones[], GSuint layer_bones_count);

    void update(float delta_time);
    void update(float delta_time, float rate);
    void update(float delta_time, std::vector<float>rates);

    void draw()const;
    void drawInstancing(GSuint _shader)const;

    void change_motion(GSuint motion, bool loop);
    void change_motion(Motion _motion);
    void change_layered_motion(GSuint layer, GSuint motion, bool loop = true);
    void change_motion_nolerp(GSuint motion, bool loop = true);
    void change_layered_motion_nolerp(GSuint layer, GSuint motion, bool loop = true);
    void transform(const GSmatrix4& matrix);

    // check motion is end
    bool is_end_motion(GSuint layer = 0) const;
    // get motion time
    float motion_time(GSuint layer = 0) const;
    // set motion time
    void motion_time(float time);
    // set layered motion time
    void layered_motion_time(GSuint layer, float time);
    // get motion end time
    float motion_end_time(GSuint layer = 0) const;
    float motion_end_time(GSuint _motion, GSuint _layer)const;
    // get bone matrix
    GSmatrix4 bone_matrix(int bone_no) const;
    // get bone count
    GSuint bone_count(GSuint layer = 0) const;
    // get motion speed rate
    float motion_speed_rate(GSuint layer = 0) const;
    // get skeleton bones count
    float skeleton_bones_count() const;
    // get bone matrices
    const std::vector<GSmatrix4>& bone_matrices() const;
    const GSmatrix4& bone_matrices(int boneNum)const;

    std::vector<GSmatrix4>& GetControlBone();
    GSmatrix4& GetControlBone(int _boneNum);

    BufferData* Buffer()const;
    InstancingData* Instancing()const;

    // get mesh id
    GSuint mesh_id() const;
    // get skeleton id
    GSuint skeleton_id() const;
    // get transform
    const GSmatrix4& transform() const;

    void apply_root_motion(GStransform& transform);
    void apply_root_motion(GStransform& transform, GSuint layer);

    void SetLerpTime(float time);
    void SetLayeredLerpTime(GSuint layer, float time);
    float GetLerpTime(GSuint layer = 0) const;

    void add_event(GSuint layer, GSuint motion, GSfloat time, std::function<void()> callback, std::string _name = "");
    void delete_event(GSuint motion);
    void delete_event(std::string _naem);

private:
    class AnimationLayer {
    public:
        AnimationLayer(GSuint animation_id, GSuint motion, bool loop = true);
        ~AnimationLayer() = default;

        void update(float delta_time, float rate);
        void change_motion(GSuint motion, bool loop = true);
        void change_motion_nolerp(GSuint motion, bool loop = true);

        bool is_end_motion() const;
        float motion_time() const;
        void motion_time(float time);
        float motion_end_time() const;
        float motion_end_time(GSuint _motion) const;
        GSmatrix4 local_bone_matrix(int bone_no) const;
        GSuint bone_count() const;
        float motion_speed_rate() const;

        void apply_root_motion(GStransform& transform);

        void add_event(GSuint motion, GSfloat time, std::function<void()> callback, std::string _name = "");
        void delete_envent(GSuint _motion);
        void delete_envent(std::string _name);

        void SetLerpTime(float time);
        float GetLerpTime() const;

        AnimationLayer(const AnimationLayer& other);

    private:
        GSuint animation_id_;
        GSuint motion_;

        GSfloat motion_timer_;
        GSfloat prev_timer_{ 0.0f };
        bool motion_loop_;
        GSfloat motion_speed_rate_;
        GSuint prev_motion_;
        GSfloat prev_motion_timer_;

        GSfloat lerp_timer_;
        GSfloat lerp_time_;
        GSfloat lerp_rate_;

        std::vector<std::unique_ptr<AnimationEvent>> events_;
    };

    GSuint mesh_id_;
    GSuint skeleton_id_;
    GSmatrix4 transform_;

    std::vector<GSmatrix4> local_bone_matrices_;
    std::vector<GSmatrix4> bone_matrices_;

    std::vector<GSmatrix4> control_bone_matrices_;

    std::vector<AnimationLayer> animation_layers_;
    std::vector<GSuint> layer_indices_; // ボーンに対応するレイヤーのインデックス

    std::unique_ptr<BufferData> m_Instancing{ std::make_unique<BufferData>() };
    static InstancingManager* m_InstancingManager;
};
#endif
