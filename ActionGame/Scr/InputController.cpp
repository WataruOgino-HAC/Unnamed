#include "InputController.h"

#include"World/World.h"
#include"GameManager.h"

InputController::InputController()
{
    m_GameManager = GameManager::GetInstance();
}

void InputController::Update(float delta_time)
{
    BaseUpdate(delta_time);

    if (gsGetKeyTrigger(GKEY_C)) {
        if (m_GameManager->GetControlMode() == 0)
            m_GameManager->ChangeControl(1);
        else
            m_GameManager->ChangeControl(0);
    }
}

GSvector2 InputController::GetLeft()
{
    GSvector2 axis{ 0.0f,0.0f };

    switch (m_GameManager->GetControlMode()) {
    case 0:
        axis = GetLeftAxis();
        if (axis.length() > 0.0f)break;
        axis = GetCrossButtonState();
        break;
    case 1:
        axis = GetWASD();
        break;
    default:
        break;
    }

    return axis;
}

GSvector2 InputController::GetRight()
{
    switch (m_GameManager->GetControlMode()) {
    case 0:
        return GetRightAxis();
    case 1:
        return GetMouseMovement();
    default:
        return GSvector2::zero();
    }
}

bool InputController::Trigger(ButtonID _ID)
{
    switch (_ID) {
    case A:
        return GetTrigger(GKEY_F, GS_XBOX_PAD_A);
    case B:
        return GetTrigger(GKEY_LSHIFT, GS_XBOX_PAD_B);
    case X:
        return GetTrigger(GMOUSE_BUTTON_1, GS_XBOX_PAD_X);
    case Y:
        return GetTrigger(GMOUSE_BUTTON_2, GS_XBOX_PAD_Y);
    case LT:
        return gsGetKeyTrigger(GKEY_Q) || GetTrigger(LeftTrriger);
    case RT:
        return gsGetKeyTrigger(GKEY_E) || GetTrigger(RightTrriger);

    default:
        return false;
    }
}

bool InputController::State(ButtonID _ID)
{
    switch (_ID) {
    case A:
        return GetState(GKEY_F, GS_XBOX_PAD_A);
    case B:
        return GetState(GKEY_LSHIFT, GS_XBOX_PAD_B);
    case X:
        return GetState(GMOUSE_BUTTON_1, GS_XBOX_PAD_X);
    case Y:
        return GetState(GMOUSE_BUTTON_2, GS_XBOX_PAD_Y);
    case LT:
        return gsGetKeyState(GKEY_Q) || GetTrigger(LeftTrriger);
    case RT:
        return gsGetKeyState(GKEY_E) || GetTrigger(RightTrriger);

    default:
        return false;
    }
}

bool InputController::Detach(ButtonID _ID)
{
    switch (_ID) {
    case A:
        return GetDetach(GKEY_F, GS_XBOX_PAD_A);
    case B:
        return GetDetach(GKEY_LSHIFT, GS_XBOX_PAD_B);
    case X:
        return GetDetach(GMOUSE_BUTTON_1, GS_XBOX_PAD_X);
    case Y:
        return GetDetach(GMOUSE_BUTTON_2, GS_XBOX_PAD_Y);
    case LT:
        return gsGetKeyDetach(GKEY_Q) || GetTrigger(LeftTrriger);
    case RT:
        return gsGetKeyDetach(GKEY_E) || GetTrigger(RightTrriger);

    default:
        return false;
    }
}

GSvector3 InputController::GetVector(IWorld* _world)
{
    const GSvector2& axis_{ GetLeft() };

    GSvector3 vec_; {
        const GStransform& camera_{ _world->camera()->transform() };
        vec_ = (camera_.forward() * axis_.y) + (camera_.right() * axis_.x);
        vec_.y = 0.0f;
    };

    return vec_;
}
