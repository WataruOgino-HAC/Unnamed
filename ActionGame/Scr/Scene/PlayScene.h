#ifndef PLAY_SCENE_H_
#define PLAY_SCENE_H_

#include"IAsyncScene.h"

#include"GameManager.h"
#include"InputController.h"

#include"World/World.h"
#include"Rendering/Fog.h"

class PlayScene :public IAsyncScene {
public:
    PlayScene();

    virtual void start()override;
    virtual void update(float delta_time)override;
    virtual void draw()const override;

    virtual void end()override;

    virtual void SceneEnd()override;

    virtual void load()override;
    virtual void unload()override;

private:
    World m_World;
    Fog m_Fog;

    bool m_EnableCount{ true };

    GameManager* m_GameManager{ GameManager::GetInstance() };
    InputController& m_Input{GameManager::GetInput()};
};

#endif
