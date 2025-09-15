#ifndef RESULT_SCENE_H_
#define RESULT_SCENE_H_

#include"IAsyncScene.h"

#include"GameManager.h"
#include"InputController.h"

#include"Assets.h"
#include"UI/SoukouMinchoText.h"
#include<UI/ResultSlider.h>

class ResultScene :public IAsyncScene {
public:
    ResultScene();

    virtual void start()override;
    virtual void update(float delta_time)override;
    virtual bool end_update(float delta_time)override;
    virtual void draw()const override;

    virtual void load()override;
    virtual void unload()override;

    virtual void end()override;

    virtual void SceneEnd()override;

private:
    void ChangeColorAlpha(float a);

private:
    GameManager* m_GameManager{ GameManager::GetInstance() };
    InputController& m_Input{GameManager::GetInput()};
    GameData& m_data{ GameManager::GetData() };

    float m_Score{ 0.0f };
    float m_FinalScore{ 0.0f };

    float m_ScoreTimer{ 2.0f };
    const float M_ScoreTime{ 2.0f };
    float m_AddScore{ false };

    ResultSlider* m_Slider{nullptr};
    SoukouMinchoText m_Soukou{ SoukouFont };

    GSvector2 m_ClearTextScale{ GSvector2::zero() };
    bool m_IsDrawClearText{ false };

    bool m_SliderEnd{ false };
    float m_Alpha{1.0f };
};

#endif
