#include "CameraRotateAround.h"
#include"World/IWorld.h"
#include"Collision/Line.h"
#include"Rendering/Field.h"

#include <cmath>
#include <GSgame.h>

#include<imgui/imgui.h>

CameraRotateAround::CameraRotateAround(IWorld* world, const GSvector3& position, const GSvector3& at)
{
    m_World = world;
    tag_ = "CameraTag";
    name_ = "Camera";

    pitch_ = (at - position).getPitch();
    yaw_ = (at - position).getYaw();

    pitch_ = std::fmod(pitch_ + 180, 360) - 180; // 0~360 => -180~+180
    pitch_ = CLAMP(pitch_, -80.0f, 30.0f);

    m_IsCursor = true;

    m_IsMove = true;
}

CameraRotateAround::~CameraRotateAround()
{
}

void CameraRotateAround::start()
{
    auto player = m_World->find_actor("Player");
    if (player == nullptr)return;

    //  randam rotation
    yaw_ += gsRandf(0.0f, 360.0f);
    pitch_ = CLAMP(pitch_, -80.0f, 30.0f);

    // find view & camera position
    GSvector3
        at = player->transform().position() + m_ReferencePointOffset,
        position = at + GSquaternion::euler(pitch_, yaw_, 0.0f) * m_PlayerOffset;

    // field collide
    Line line{ at, position };
    GSvector3 intersect;
    if (m_World->field()->collide(line, &intersect)) {
        BoundingSphere coll{ 0.1f,intersect };
        m_World->field()->collide(coll, &intersect);
        position = intersect;
    }

    m_Position = position;
    transform_.position(m_Position);
    transform_.lookAt(at);

    //  player forward is camera forward
    GSvector3 look_{ transform().forward() }; look_.y = 0.0f;
    player->transform().rotation(GSquaternion::lookRotation(look_));
}

void CameraRotateAround::update(float delta_time)
{
    m_Player = m_World->find_actor("Player");
    if (m_Player.expired())return;

    GSvector2 axis{ InputAxis(0) };

    // rotate 
    yaw_ += -axis.x * delta_time;
    pitch_ += -axis.y * delta_time;

    //pitch_ = CLAMP(pitch_, -50.0f, 30.0f);
    pitch_ = CLAMP(pitch_, -64.0f, 16.0f);

    // find view & camera position
    GSvector3
        at = m_Player.lock()->transform().position() + m_ReferencePointOffset,
        position = at + GSquaternion::euler(pitch_, yaw_, 0.0f) * m_PlayerOffset;

    // field collide
    Line line{ at, position };
    GSvector3 intersect;
    if (m_World->field()->collide(line, &intersect)) {
        BoundingSphere coll{ 0.1f,intersect };
        m_World->field()->collide(coll, &intersect);
        position = intersect;
    }

    const float SmoothTime{ 6.0f };
    const float MaxSpeed{ 1.0f };

    position = GSvector3::smoothDamp(
        transform_.position(), position, m_Velocity, SmoothTime, MaxSpeed, delta_time);

    if (m_IsMove)m_Position = position;
    transform_.position(m_Position);
    transform_.lookAt(at);

    // アスペクト比を設定
    auto& window = gslib::Window::instance();
    m_Aspect = static_cast<float>(window.get_width()) / window.get_height();

#ifdef _DEBUG
    ImGui::Begin("Camera Position"); {
        ImGui::DragFloat3("PlayerOffset", m_PlayerOffset);
        ImGui::DragFloat3("Reference", m_ReferencePointOffset);
        ImGui::Text("");
        ImGui::DragFloat2("Axis", axis);
        ImGui::DragFloat3("position", m_Position);
        ImGui::DragFloat3("At", at);
    }ImGui::End();
#endif

    GSmatrix4 view_{ GS_MATRIX4_IDENTITY }, projection_{ GS_MATRIX4_IDENTITY };
    GetViewMatrix(view_); gsMatrix4PerspectiveRH(&projection_, m_FoV + 10.0f, m_Aspect, m_NearClip, m_FarClip);
    gsUpdateFrustumEx(&view_, &projection_);
}

void CameraRotateAround::draw() const
{
    // view, watch position
    GSvector3
        eye = transform_.position(),
        at = eye + transform_.forward();
    //	view up
    GSvector3 up = transform_.up();

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(m_FoV, m_Aspect, m_NearClip, m_FarClip);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(
        eye.x, eye.y, eye.z,
        at.x, at.y, at.z,
        up.x, up.y, up.z
    );
}

void CameraRotateAround::draw_gui() const
{
    return;
    gsFontParameter(0, 20, "ＭＳ ゴシック");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    gsTextPos(gslib::Window::instance().get_width() / 2, gslib::Window::instance().get_height() / 2);
    gsDrawText("+");
}

void CameraRotateAround::handle_message(const std::string& message, void* param) {
    if (message == "GetViewMatrix") {
        GetViewMatrix(*(GSmatrix4*)param);
    }
    if (message == "InvViewProj") {
        auto* mat = static_cast<GSmatrix4*>(param);
        GSmatrix4 view, proj;
        GetViewMatrix(view);
        GetProjectionMatrix(proj);
        (*mat) = (view * proj).getInverse();
    }

    if (message == "PlayerDeath") {
        m_IsMove = false;
    }
}

GSvector2 CameraRotateAround::InputAxis(GSuint padNum)
{
    GSvector2 axis_{ m_Input.GetRightAxis().normalized() };
    if (m_GameManager->GetControlMode() == 1)axis_ = m_Input.GetMouseMovement();

    return axis_;
}

void CameraRotateAround::GetViewMatrix(GSmatrix4& mat)const {
    GSvector3
        eye = transform_.position(),
        at = eye + transform_.forward(),
        up = transform_.up();
    //// 右手系のビュー行列
    gsMatrix4LookAtRH(&mat, &eye, &at, &up);
}

void CameraRotateAround::GetProjectionMatrix(GSmatrix4& mat)const {
    // 右手系のプロジェクション行列
    gsMatrix4PerspectiveRH(&mat, m_FoV, m_Aspect, m_NearClip, m_FarClip);
}
