#ifndef TITLE_SCENE_H_
#define TITLE_SCENE_H_

#include"IAsyncScene.h"

#include"GameManager.h"
#include"InputController.h"

class TitleScene :public IAsyncScene {
public:
    TitleScene();

    virtual void start()override;
    virtual void update(float delta_time)override;
    virtual bool end_update(float delta_time)override;
    virtual void draw()const override;

    virtual void end()override;

    virtual void load()override;
    virtual void unload()override;

private:
    void ChangeColorAlpha(float a);

private:
    GameManager* m_GameManager{ GameManager::GetInstance() };
    InputController& m_Input{ GameManager::GetInput() };

    float m_Alpha{ 1.0f };
};

#endif
