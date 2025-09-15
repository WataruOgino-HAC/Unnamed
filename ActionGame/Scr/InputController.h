#ifndef INPUT_CONTROLLER_H_
#define INPUT_CONTROLLER_H_

#include"InputManager.h"

class GameManager;
class IWorld;

class InputController :public InputManager{
public:
    enum ButtonID {
        A,
        B,
        X,
        Y,
        LT,
        RT,
    };

public:
    InputController();

    void Update(float delta_time)override;

    GSvector2 GetLeft();
    GSvector2 GetRight();

    bool Trigger(ButtonID _ID);
    bool State(ButtonID _ID);
    bool Detach(ButtonID _ID);

    GSvector3 GetVector(IWorld* _world);

private:
    GameManager* m_GameManager{ nullptr };
};

#endif
