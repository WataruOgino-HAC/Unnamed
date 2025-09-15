#ifndef INPUT_MANAGER_H_
#define INPUT_MANAGER_H_

#include<gslib.h>

enum GsuShort {
    LeftTrriger,
    RightTrriger,
};

class InputManager {
public:
    InputManager() = default;
    InputManager(const GSuint PadNum);

public:
    virtual void Update(float delta_time);

    GSvector2 GetLeftAxis(const GSuint PadNum);
    GSvector2 GetLeftAxis();

    GSvector2 GetRightAxis(const GSuint PadNum);
    GSvector2 GetRightAxis();

    GSvector2 GetCrossButtonTrigger(const GSuint PadNum);
    GSvector2 GetCrossButtonTrigger();

    GSvector2 GetCrossButtonState(const GSuint PadNum);
    GSvector2 GetCrossButtonState();

    void IsVibration(bool flag);
    bool IsVibration()const;

    void SetVibration(const GSuint PadNum, float left, float right);
    void SetVibration(const GSuint PadNum, float left, float right, float time);

    void SetVibration(float left, float right);
    void SetVibration(float left, float right, float time);

    void SetVibration(const GSuint PadNum, GSvector2 vector);
    void SetVibration(const GSuint PadNum, GSvector2 vector, float time);


    void SetVibration(GSvector2 vector);
    void SetVibration(GSvector2 vector, float time);

    void SetVibration(const GSuint PadNum, GSvector3 vector);
    void SetVibration(const GSuint PadNum, GSvector3 vector, float time);

    void SetVibration(GSvector3 vector);
    void SetVibration(GSvector3 vector, float time);

    GSvector2 GetWASD();

    GSvector2 GetMouseMovement();

    GSvector2 GetMousePosition();

    bool GetKeyState(GKEYCODE gkey);
    bool GetMouseState(GMOUSTATE gmouse);
    bool GetState(GSushort button);

    bool GetState(GKEYCODE gkey, GSushort button);
    bool GetState(GMOUSTATE gmouse, GSushort button);
    bool GetState(GKEYCODE gkey, GsuShort button);
    bool GetState(GMOUSTATE gmouse, GsuShort button);

    bool GetKeyTrigger(GKEYCODE gkey);
    bool GetMouseTrigger(GMOUSTATE gmouse);
    bool GetTrigger(GSushort button);

    bool GetTrigger(GKEYCODE gkey, GSushort button);
    bool GetTrigger(GMOUSTATE gmouse, GSushort button);
    bool GetTrigger(GKEYCODE gkey, GsuShort button);
    bool GetTrigger(GMOUSTATE gmouse, GsuShort button);

    bool GetDetach(GSushort button);

    bool GetDetach(GKEYCODE gkey, GSushort button);
    bool GetDetach(GMOUSTATE gmouse, GSushort button);
    bool GetDetach(GKEYCODE gkey, GsuShort button);
    bool GetDetach(GMOUSTATE gmouse, GsuShort button);

    bool GetTrigger(GsuShort button);
    bool GetTrigger(GSuint PadNum, GsuShort button);

    bool GetState(GsuShort button);
    bool GetState(GSuint padNum, GsuShort button);

    bool GetDetach(GsuShort button);
    bool GetDetach(GSuint padNum, GsuShort button);

    bool GetPadTDetach(GsuShort button);
    bool GetPadTDetach(GSuint PadNum, GsuShort button);

protected:
    void Initialize();
    void BaseUpdate(float _deltaTime);

protected:
    GSuint m_PadNum{ 0 };

    float left{ 0.0f };
    float right{ 0.0f };

    float vibrationTime{ 0.0f };
    bool isVibration{ false };

    bool m_IsCanVibration{ true };
};

#endif
