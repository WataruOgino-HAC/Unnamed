#ifndef CAMERA_ROTAtE_AROUND_H_
#define CAMERA_ROTAtE_AROUND_H_

#include"Camera.h"

#include"InputController.h"
#include"GameManager.h"

class CameraRotateAround :public Camera {
public:
    CameraRotateAround(IWorld* world, const GSvector3& position, const GSvector3& at);
    virtual ~CameraRotateAround()override;

    virtual void start();
    virtual void update(float delta_time)override;
    virtual void draw()const override;
    virtual void draw_gui()const override;
    virtual void handle_message(const std::string& message, void* param);

    GSvector3 GetPlayerOffset()const { return m_PlayerOffset; }
    GSvector3 GetPointOffset()const { return m_ReferencePointOffset; }

    virtual void GetViewMatrix(GSmatrix4& mat)const override;
    virtual void GetProjectionMatrix(GSmatrix4& mat)const override;

private:
    GSvector2 InputAxis(GSuint padNum);

private:
    float yaw_{ 0.0f };
    float pitch_{ 0.0f };

    GSvector3 m_Position{ 0.0f,0.0f,0.0f };
    float m_LerpTime{ 2.0f };

    InputController& m_Input{ GameManager::GetInput() };

    GameManager* m_GameManager{ GameManager().GetInstance() };

    GSvector3
        m_PlayerOffset{ 0.0f,10.0f,-10.0f },
        m_ReferencePointOffset{ 0.0f,1.0f,0.0f };

    // 視野角
    float m_FoV{ 45.0f };
    // アスペクト比
    float m_Aspect{ 16.0f / 9 };
    // 近クリップ面
    float m_NearClip{ 0.1f };
    // 遠クリップ面
    float m_FarClip{ 384.0f };

    bool m_IsCursor{ false };

    bool m_IsMove{ true };

    std::weak_ptr<Actor> m_Player;
};

#endif
