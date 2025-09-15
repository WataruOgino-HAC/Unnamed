#include "InputManager.h"

InputManager::InputManager(const GSuint PadNum) :
    m_PadNum{ PadNum }
{
    Initialize();
}

void InputManager::Update(float delta_time)
{
    BaseUpdate(delta_time);
}

GSvector2 InputManager::GetLeftAxis(const GSuint PadNum)
{
    GSvector2 axis{ 0.0f,0.0 };

    gsXBoxPadGetLeftAxis(PadNum, &axis);

    return axis;
}

GSvector2 InputManager::GetLeftAxis()
{
    return GetLeftAxis(m_PadNum);
}

GSvector2 InputManager::GetRightAxis(const GSuint PadNum)
{
    GSvector2 axis{ 0.0f,0.0f };

    gsXBoxPadGetRightAxis(PadNum, &axis);

    return axis;
}

GSvector2 InputManager::GetRightAxis()
{
    return GetRightAxis(m_PadNum);
}

GSvector2 InputManager::GetCrossButtonTrigger(const GSuint PadNum)
{
    GSvector2 axis{ 0.0f,0.0f };

    if (gsXBoxPadButtonTrigger(PadNum, GS_XBOX_PAD_LEFT))axis.x = -1;
    else if (gsXBoxPadButtonTrigger(PadNum, GS_XBOX_PAD_RIGHT))axis.x = +1;

    if (gsXBoxPadButtonTrigger(PadNum, GS_XBOX_PAD_UP))axis.y = +1;
    else if (gsXBoxPadButtonTrigger(PadNum, GS_XBOX_PAD_DOWN))axis.y = -1;

    return axis;
}

GSvector2 InputManager::GetCrossButtonTrigger()
{
    return GetCrossButtonTrigger(m_PadNum);
}

GSvector2 InputManager::GetCrossButtonState(const GSuint PadNum)
{
    GSvector2 axis{ 0.0f,0.0f };

    if (gsXBoxPadButtonState(PadNum, GS_XBOX_PAD_LEFT))axis.x = -1;
    else if (gsXBoxPadButtonState(PadNum, GS_XBOX_PAD_RIGHT))axis.x = +1;

    if (gsXBoxPadButtonState(PadNum, GS_XBOX_PAD_UP))axis.y = +1;
    else if (gsXBoxPadButtonState(PadNum, GS_XBOX_PAD_DOWN))axis.y = -1;

    return axis;
}

GSvector2 InputManager::GetCrossButtonState()
{
    return GetCrossButtonState(m_PadNum);
}

void InputManager::IsVibration(bool flag)
{
    m_IsCanVibration = flag;
}

bool InputManager::IsVibration() const
{
    return m_IsCanVibration;
}

void InputManager::SetVibration(const GSuint PadNum, float left, float right)
{
    SetVibration(PadNum, left, right, 60.0f);
}

void InputManager::SetVibration(const GSuint PadNum, float left, float right, float time)
{
    if (m_IsCanVibration)gsXBoxPadSetVibration(PadNum, left, right);

    vibrationTime = time;
    isVibration = true;
}

void InputManager::SetVibration(float left, float right)
{
    SetVibration(m_PadNum, left, right, 60.0f);
}

void InputManager::SetVibration(float left, float right, float time)
{
    SetVibration(m_PadNum, left, right, time);
}

void InputManager::SetVibration(const GSuint PadNum, GSvector2 vector)
{
    SetVibration(PadNum, vector, 60.0f);
}

void InputManager::SetVibration(const GSuint PadNum, GSvector2 vector, float time)
{
    float l{ 0.0f, }, r{ 0.0f };

    if (vector.x > 0.0f)r = vector.x;
    if (vector.x < 0.0f)l = ABS(vector.x);

    SetVibration(PadNum, l, r, time);
}

void InputManager::SetVibration(GSvector2 vector)
{
    SetVibration(vector, 60.0f);
}

void InputManager::SetVibration(GSvector2 vector, float time)
{
    SetVibration(m_PadNum, vector, time);
}

void InputManager::SetVibration(const GSuint PadNum, GSvector3 vector)
{
    SetVibration(PadNum, vector, 60.0f);
}

void InputManager::SetVibration(const GSuint PadNum, GSvector3 vector, float time)
{
    float l{ 0.0f, }, r{ 0.0f };

    if (vector.x > 0.0f)r = 1;
    if (vector.x < 0.0f)l = 1;

    SetVibration(PadNum, l, r, time);
}

void InputManager::SetVibration(GSvector3 vector)
{
    SetVibration(vector, 60.0f);
}

void InputManager::SetVibration(GSvector3 vector, float time)
{
    SetVibration(m_PadNum, vector, time);
}

GSvector2 InputManager::GetWASD()
{
    GSvector2 axis{ 0.0f,0.0f };

    if (gsGetKeyState(GKEY_A))axis.x -= 1;
    if (gsGetKeyState(GKEY_D))axis.x += 1;

    if (gsGetKeyState(GKEY_W))axis.y += 1;
    if (gsGetKeyState(GKEY_S))axis.y -= 1;

    return axis.normalized();
}

GSvector2 InputManager::GetMouseMovement()
{
    GSvector2 axis{ 0.0f,0.0f };
    int v{ 0 }, h{ 0 };

    gsGetMouseVelocity(&h, &v, 0);
    axis.x = h; axis.y = -v;

    return axis;
}

GSvector2 InputManager::GetMousePosition()
{
    GSvector2 axis{ 0.0f,0.0f };
    int x{ 0 }, y{ 0 };

    gsGetMouseCursorPosition(&x, &y);
    axis.x = x; axis.y = -y;

    return axis;
}

bool InputManager::GetKeyState(GKEYCODE gkey)
{
    return gsGetKeyState(gkey);
}

bool InputManager::GetMouseState(GMOUSTATE gmouse)
{
    return gsGetMouseButtonState(gmouse);
}

bool InputManager::GetState(GSushort button)
{
    return gsXBoxPadButtonState(m_PadNum, button);
}

bool InputManager::GetState(GKEYCODE gkey, GSushort button)
{
    return
        gsGetKeyState(gkey) ||
        gsXBoxPadButtonState(m_PadNum, button);
}

bool InputManager::GetState(GMOUSTATE gmouse, GSushort button)
{
    return
        gsGetMouseButtonState(gmouse) ||
        gsXBoxPadButtonState(m_PadNum, button);
}

bool InputManager::GetState(GKEYCODE gkey, GsuShort button)
{
    return
        gsGetKeyState(gkey) ||
        GetState(button);
}

bool InputManager::GetState(GMOUSTATE gmouse, GsuShort button)
{
    return
        gsGetMouseButtonState(gmouse) ||
        GetState(button);
}

bool InputManager::GetKeyTrigger(GKEYCODE gkey)
{
    return gsGetKeyTrigger(gkey);
}

bool InputManager::GetMouseTrigger(GMOUSTATE gmouse)
{
    return gsGetMouseButtonTrigger(gmouse);
}

bool InputManager::GetTrigger(GSushort button)
{
    return gsXBoxPadButtonTrigger(m_PadNum, button);
}

bool InputManager::GetTrigger(GKEYCODE gkey, GSushort button)
{
    return
        gsGetKeyTrigger(gkey) ||
        gsXBoxPadButtonTrigger(m_PadNum, button);
}

bool InputManager::GetTrigger(GMOUSTATE gmouse, GSushort button)
{
    return
        gsGetMouseButtonTrigger(gmouse) ||
        gsXBoxPadButtonTrigger(m_PadNum, button);
}

bool InputManager::GetTrigger(GKEYCODE gkey, GsuShort button)
{
    return
        gsGetKeyTrigger(gkey) ||
        GetTrigger(button);
}

bool InputManager::GetTrigger(GMOUSTATE gmouse, GsuShort button)
{
    return
        gsGetMouseButtonTrigger(gmouse) ||
        GetTrigger(button);
}

bool InputManager::GetDetach(GSushort button)
{
    return gsXBoxPadButtonDetach(m_PadNum, button);
}

bool InputManager::GetDetach(GKEYCODE gkey, GSushort button)
{
    return
        gsGetKeyDetach(gkey) ||
        gsXBoxPadButtonDetach(m_PadNum, button);
}

bool InputManager::GetDetach(GMOUSTATE gmouse, GSushort button)
{
    return
        gsGetMouseButtonDetach(gmouse) ||
        gsXBoxPadButtonDetach(m_PadNum, button);
}

bool InputManager::GetDetach(GKEYCODE gkey, GsuShort button)
{
    return
        gsGetKeyDetach(gkey) ||
        GetPadTDetach(button);
}

bool InputManager::GetDetach(GMOUSTATE gmouse, GsuShort button)
{
    return
        gsGetMouseButtonDetach(gmouse) ||
        GetPadTDetach(button);
}

bool InputManager::GetTrigger(GsuShort button)
{
    return GetTrigger(m_PadNum, button);
}

bool InputManager::GetTrigger(GSuint PadNum, GsuShort button)
{
    float t = { 0.0f };

    if (button == LeftTrriger) {
        float l = gsXBoxPadGetLeftTrigger(PadNum);
        t = left > 0.0f ? 0.0f : l;
        left = l;
    }
    else if (button == RightTrriger) {
        float r = gsXBoxPadGetRightTrigger(PadNum);
        t = right > 0.0f ? 0.0f : r;
        right = r;
    }

    if (t == 0.0f)return false;

    return true;
}

bool InputManager::GetState(GsuShort button)
{
    return GetState(m_PadNum, button);
}

bool InputManager::GetState(GSuint padNum, GsuShort button)
{
    float t{ 0.0f };

    if (button == GsuShort::LeftTrriger)
        t = gsXBoxPadGetLeftTrigger(padNum);
    else if (button == GsuShort::RightTrriger)
        t = gsXBoxPadGetRightTrigger(padNum);

    if (t > 0.0f)return true;

    return false;
}

bool InputManager::GetDetach(GsuShort button)
{
    return GetDetach(m_PadNum, button);
}

bool InputManager::GetDetach(GSuint padNum, GsuShort button)
{
    return false;
}

bool InputManager::GetPadTDetach(GsuShort button)
{
    return GetPadTDetach(m_PadNum, button);
}

bool InputManager::GetPadTDetach(GSuint PadNum, GsuShort button)
{
    float
        t = { 0.0f },
        l = gsXBoxPadGetLeftTrigger(PadNum),
        r = gsXBoxPadGetRightTrigger(PadNum);

    if (button == GsuShort::LeftTrriger) {
        t = left > 0.0f ? l : 1.0f;
        left = l;
    }

    if (button == GsuShort::RightTrriger) {
        t = right > 0.0f ? r : 1.0f;
        right = r;
    }

    if (!(t > 0.0f))return true;

    return false;
}

void InputManager::Initialize()
{
    left = 0.0f;
    right = 0.0f;

    isVibration = false;
}

void InputManager::BaseUpdate(float _deltaTime)
{
    if (vibrationTime > 0.0f)
        vibrationTime -= _deltaTime;
    else {
        gsXBoxPadSetVibration(m_PadNum, 0.0f, 0.0f);
        isVibration = false;
    }
}
