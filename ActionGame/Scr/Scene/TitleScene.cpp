#include "TitleScene.h"

#include<Tween/Tween.h>

#include"Assets.h"
#include"UI/SoukouMinchoText.h"
#include"Config.h"

TitleScene::TitleScene()
{
    name = "TitleScene";
}

void TitleScene::start()
{
    m_IsEnd = false;

    ChangeColorAlpha(0.0f);
    gsStopBGM();
    gsPlayBGM(TitleBGM);
    gsSetVolumeBGM(1.0f);
}

void TitleScene::update(float delta_time)
{
    if (m_Input.GetKeyTrigger(GKEY_RETURN) || m_Input.GetTrigger(GS_XBOX_PAD_A))
        m_GameManager->ChangeScene("PlayScene");
}

bool TitleScene::end_update(float delta_time)
{
    float volume{ gsGetVolumeBGM() };

    if (volume > 0.0f) {
        volume -= delta_time / 60.0f;
        gsSetVolumeBGM(volume);
        return true;
    }
    gsStopBGM();
    return false;
}

void TitleScene::draw() const
{
    const SoukouMinchoText SOUKOU{ SoukouFont };

    SOUKOU.DrawSprite2D(IronWall, nullptr, nullptr, nullptr, nullptr, nullptr, 0);

    const GSvector2& win_{ Config::DefaultWindowSizeX,Config::DefaultWindowSizeY };

    std::string text_{ "Un named planet" };
    const float s_{ 1.5f };
    GSvector2 sca_{ GSvector2::one() * s_ };
    GSvector2 cen_{ SOUKOU.GetCenter(text_) };
    GSvector2 pos_{ win_.x / 2.0f - cen_.x * s_,win_.y / 2.0f - 64.0f };
    SOUKOU.Draw2D(text_, &pos_, nullptr, &sca_, 0.0f);

    text_ = "Press A Button to start";
    pos_.x = win_.x / 2.0f - SOUKOU.GetCenter(text_).x;
    pos_.y = win_.y - (win_.y - pos_.y) / 2.0f;
    GScolor4 color_{ 1.0f,1.0f,1.0f,m_Alpha };
    SOUKOU.Draw2D(text_, &pos_, &color_);
}

void TitleScene::end()
{
    Tween::Clear();
}

void TitleScene::load()
{
    ExLoadBGM(TitleBGM, "Assets/BGM/maou_bgm_cyber35.ogg", true);
}

void TitleScene::unload()
{
}

void TitleScene::ChangeColorAlpha(float a)
{
    Tween::Value(m_Alpha, a, 60,
        [=](float val) {
            m_Alpha = val;
        }
    ).OnComplete(
        [=] {
            ChangeColorAlpha(m_Alpha == 0.0f ? 1.0f : 0.0f);
        }
    );
}
