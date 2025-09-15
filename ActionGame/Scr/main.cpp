#include<GSgame.h>
#include<GSstandard_shader.h>
#include<GSeffect.h>
#include<format>

#include"Config.h"
#include"GameManager.h"
#include"TimeManager.h"

#include"Tween/Tween.h"

#include"Scene/AsyncSceneManager.h"

#include"Scene/TitleScene.h"
#include"Scene/PlayScene.h"
#include"Scene/ResultScene.h"

#include"GameData.h"

#include"UI/SoukouMinchoText.h"
#include"Assets.h"

class MyGame :public gslib::Game {
public:
#ifdef _DEBUG
    MyGame() :gslib::Game(1280, 720, false) {};
#elifdef _TEST
    MyGame() :gslib::Game(1280, 720, false) {};
#else
    MyGame() :gslib::Game(1280, 720, true) {};
#endif // _DEBUG

    void start() override {
        gsLoadTexture(SoukouFont, "Assets/UI/SoukouHankaku.png");
        gsLoadTexture(LoadCircleTexture, "Assets/UI/LoadingCircle5.png");
        gsLoadTexture(IronWall, "Assets/UI/Iron.png");

#ifndef _DEBUG
        m_IsFPS = false;
#else
        m_GameManager->GetInput().IsVibration(false);
#endif

        gsHideMouseCursor();
        m_IsClampMouse = true;

        gsInitDefaultShader();

        static const GSuint shadow_map_size[] = { 2048, 2048 };
        gsCreateShadowMap(2, shadow_map_size, GS_TRUE);
        gsSetShadowMapDistance(60.0f);
        gsSetShadowMapCascadeLamda(0.7f);
        gsSetShadowMapAttenuation(0.1f);

        gsEnable(GS_FRUSTUM_CULLING);

        gsInitEffect();

        m_GameManager->Start();
        m_GameManager->SetSceneManager(&m_SceneManager);
        Config::CalcWindowSize();

        m_SceneManager.add("TitleScene", new TitleScene());
        m_SceneManager.add("PlayScene", new PlayScene());
        m_SceneManager.add("ResultScene", new ResultScene());

        m_SceneManager.change("TitleScene");
    }

    void update(float delta_time) override {

        if (gsGetKeyTrigger(GKEY_L)) {
            m_IsFPS = !m_IsFPS;
        }
        else if (gsGetKeyTrigger(GKEY_V)) {
            auto& input_{ m_GameManager->GetInput() };
            const bool flag_{ input_.IsVibration() };
            input_.IsVibration(!flag_);
        }
        else if (gsGetKeyTrigger(GKEY_M)) {
            switch (m_IsClampMouse) {
            case true:
                gsShowMouseCursor(); break;
            case false:
                gsHideMouseCursor(); break;
            }
            m_IsClampMouse = !m_IsClampMouse;
        }

        m_time->Update(delta_time);
        m_GameManager->Update(delta_time);

        Tween::Update(m_time->Delta_Time());
        Config::CalcWindowSize();

        m_SceneManager.update(m_time->Delta_Time());

        m_Soukou.SetText(std::format("fps:{:05.1f}", m_time->FPS()));

        if (m_IsClampMouse) {
            int x, y; gsGetMouseCursorPosition(&x, &y);
            x = CLAMP(x, 0, Config::WindowSize().x);
            y = CLAMP(y, 0, Config::WindowSize().y);
            gsSetMouseCursorPosition(x, y);
        }

        if (gsGetKeyState(GKEY_SPACE)) {
            if (gsGetKeyTrigger(GKEY_RIGHTARROW))
                m_time->HitStop(1.0f, 0.1f);
            else
                m_time->HitStop(0.0, 0.1f);
        }
        else if (gsGetKeyState(GKEY_RIGHTARROW))
            m_time->HitStop(4.0f, 0.1f);
        else if (gsGetKeyState(GKEY_LEFTARROW))
            m_time->HitStop(0.5f, 0.1f);
        else if (gsGetKeyState(GKEY_DOWNARROW))
            m_time->HitStop((1.0f / m_time->FPS()) * 10.0f, 0.1f);
    }

    void draw()override {
        m_SceneManager.draw();

        if (m_IsFPS) m_Soukou.Draw();
    }

    void end()override {
        m_SceneManager.end();

        delete m_GameManager;

        gsDeleteTexture(SoukouFont);
        gsDeleteTexture(LoadCircleTexture);
        gsDeleteTexture(IronWall);
        gsFinishEffect();
    }

    bool is_running()override {
        if (gsXBoxPadButtonState(0, GS_XBOX_PAD_BACK) &&
            gsXBoxPadButtonState(0, GS_XBOX_PAD_START)) {
            return false;
        }
        else if (gsGetKeyTrigger(GKEY_ESCAPE)) {
            return false;
        }
        else if (m_GameManager->IsGameEnd()) {
            return false;
        }

        return true;
    }

private:
    AsyncSceneManager m_SceneManager{};

    GameManager* m_GameManager{ new GameManager() };
    TimeManager* m_time{ TimeManager::Instance() };

    SoukouMinchoText m_Soukou{ SoukouFont ,{0.0f,0.0f},{0.0f,1.0f,0.0f,1.0f},{0.5f,0.5f} };

    bool m_IsFPS{ true };
    bool m_IsClampMouse{ true };
};

int main() {
    return MyGame().run();
};
