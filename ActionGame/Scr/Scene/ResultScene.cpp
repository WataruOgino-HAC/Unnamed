#include "ResultScene.h"

#include"Config.h"
#include"Assets.h"
#include"UI/Slider.h"
#include"Tween/Tween.h"
#include<format>

using namespace std;

ResultScene::ResultScene()
{
    name = "ResultScene";
}

void ResultScene::start()
{
    m_IsEnd = false;

    m_Slider = new ResultSlider{ PlayerHP_Field,PlayerHP_Gage,PlayerHP_Gage,GSvector2::zero(),GSvector2::one(),0.0f };

    m_Score = m_FinalScore;
    const float rate{ m_data.playerDead ? 0.1f : 1.0f };

    m_FinalScore += ((m_data.killCount / 10.0f) * (m_data.time / 90.0f)) * rate;

    auto texture{ gsGetTexture(PlayerHP_Field) };
    m_Slider->SetCenter({ (float)(texture->dwWidth / 2.0f),(float)(texture->dwHeight / 2.0f) });

    m_AddScore = m_FinalScore - m_Score;

    ChangeColorAlpha(0.0f);

    m_SliderEnd = false;
    m_ScoreTimer = M_ScoreTime;

    m_Slider->Value() = m_Score / 100.0f;
    m_Slider->Start();
}

void ResultScene::update(float delta_time)
{
    if (m_Input.GetTrigger(GKEY_RETURN, GS_XBOX_PAD_A)) {
        if (!m_SliderEnd) {
            m_SliderEnd = true;
            m_ScoreTimer = 0.0f;
        }
        else {
            m_GameManager->ChangeScene("TitleScene");
        }
    }
    else if (gsGetKeyTrigger(GKEY_O)) {
        m_Score = 100.0f;
    }

    if (!m_SliderEnd) {
        m_Score += (m_AddScore / M_ScoreTime) * delta_time / 60.0f;
        if (m_Score >= m_FinalScore) {
            m_SliderEnd = true;
            m_Score = m_FinalScore;
        }
    }

    const auto w{ Config::DefaultWindowSizeX }, h{ Config::DefaultWindowSizeY };

    string text{ format("{:04.1f}%",m_Slider->Value() * 100.0f) };
    m_Soukou.SetText(text);

    m_Slider->Position({ w / 2.0f - m_Soukou.GetCenter().x,h / 2.0f - 32.0f });

    auto texture{ gsGetTexture(PlayerHP_Field) };
    float
        x{ m_Slider->Position().x + (float)(texture->dwWidth / 2.0f) + 16.0f },
        y{ m_Slider->Position().y - m_Soukou.GetCenter().y };
    m_Soukou.Position({ x,y });

    m_Slider->Value() = m_Score / 100.0f;
    m_Slider->Update(delta_time);

    if (m_Slider->Value() >= 1.0f && !m_IsDrawClearText) {
        m_IsDrawClearText = true;

        Tween::Vector2(GSvector2::zero(), GSvector2::one() * 2.0f, 60.0f, [=](GSvector2 val) {
            m_ClearTextScale = val;
            }
        ).Ease(EaseType::EaseOutBounce);
    }
}

bool ResultScene::end_update(float delta_time)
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

void ResultScene::draw() const
{
    m_Slider->DrawSprite2D(IronWall, nullptr, nullptr, nullptr, nullptr, nullptr, 0);

    const auto w{ Config::DefaultWindowSizeX }, h{ Config::DefaultWindowSizeY };

    std::string text{ "Results and Progress" };
    GSvector2 pos_{ 32,32 };
    m_Soukou.Draw2D(text, &pos_);

    float score{ !m_data.playerDead ? m_data.time : 0.0f };
    text = { std::format("Time:{:06.2f}",score) };
    pos_ = { (w / 2.0f) - m_Soukou.GetCenter(text).x,m_Slider->Position().y - 96.0f };
    GScolor color_{ 1.0f,1.0f,1.0f,1.0f }; {
        const bool& d{ m_data.playerDead };
        color_.b = color_.g = d ? 0.0f : 1.0f;
    }
    m_Soukou.Draw2D(text, &pos_, &color_);

    //  kill count text
    text = std::format("Kill:{:03d}", m_data.killCount);
    pos_ = { (w / 2.0f) - m_Soukou.GetCenter(text).x,pos_.y - 46.0f };
    m_Soukou.Draw2D(text, &pos_);

    if (m_SliderEnd) {
        text = { "Press A Button to Title" };
        pos_.x = w / 2.0f - m_Soukou.GetCenter(text).x;
        pos_.y = m_Slider->Position().y + (h - m_Slider->Position().y) / 2.0f;
        GScolor color{ 1.0f,1.0f,1.0f,m_Alpha };
        m_Soukou.Draw2D(text, &pos_, &color);
    }

    //  game clear text
    if (m_IsDrawClearText) {
        string gameClear{ "Game Clear!" };
        const GSvector2 p_{ m_Soukou.GetCenter(gameClear) };
        const  GSvector2 pos_{ w / 2.0f - (p_.x * m_ClearTextScale.x),h / 2.0f + p_.y * m_ClearTextScale.y };
        const GScolor color_{ 1.0f,1.0f,0.0f,1.0f };

        m_Soukou.Draw2D(gameClear, &pos_, &color_, &m_ClearTextScale, 0.0f);
    }

    m_Slider->Draw();
    m_Soukou.Draw();
}

void ResultScene::load()
{
    ExLoadTexture(PlayerHP_Field, "Assets/UI/Player/HP_Field.png");
    ExLoadTexture(PlayerHP_Gage, "Assets/UI/Player/HP_Gage.png");
}

void ResultScene::unload()
{
    gsDeleteBGM(PlayBGM);
}

void ResultScene::end()
{
    m_data.Reset();
    delete m_Slider;
    Tween::Clear();
}

void ResultScene::SceneEnd()
{
    m_IsEnd = true;
}

void ResultScene::ChangeColorAlpha(float a)
{
    Tween::Value(m_Alpha, a, 60.0f,
        [=](float val) {
            m_Alpha = val;
        }
    ).OnComplete(
        [=] {
            ChangeColorAlpha(m_Alpha == 0.0f ? 1.0f : 0.0f);
        }
    );
}
