#ifndef GAME_MANAGER_H_
#define GAME_MANAGER_H_

#include<functional>
#include<vector>
#include<string>

#include"Audio/AudioSetting.h"
#include"InputController.h"
#include"TimeManager.h"
#include"GameData.h"

#include"Scene/AsyncSceneManager.h"

class GameManager {
private:
    static GameManager* m_Instance;

    enum Control {
        Controller,
        KeyMouse,
    };

public:
    GameManager();
    GameManager(GameManager* manager);
    ~GameManager();

    static GameManager* GetInstance();
    static InputController& GetInput();
    static GameData& GetData();
    static TimeManager& GetTime();

    const int GetControlMode()const;
    void ChangeControl(const int _c);

    void SetSceneManager(AsyncSceneManager* _sceneManager);
    std::string GetPrevScene()const;
    std::string GetBackScene()const;
    std::string GetNextScene()const;
    void ChangeScene(std::string _sceneName);

public:
    void Start();
    void Update(float delta_time);

    void AddEndEvent(std::function<void()> _event);

    /// <summary>
    /// end game
    /// </summary>
    void OnGameEnd();

    /// <summary>
    /// return game end flag
    /// </summary>
    /// <returns>end flag</returns>
    bool IsGameEnd()const;

public:
    AudioSetting m_Audio;

private:
    bool m_IsGameEnd{ false };
    std::vector<std::function<void()>> m_EndEvent;

    Control m_Control{ Control::Controller };

    AsyncSceneManager* m_SceneManager{ nullptr };
    std::string m_BackScene{ "" };
    std::string m_NextScene{ "TitleScene" };
};

#endif
