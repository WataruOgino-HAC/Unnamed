#include "GameManager.h"

#include"Scene/IAsyncScene.h"

#include<imgui/imgui.h>

GameManager* GameManager::m_Instance{ nullptr };

GameManager::GameManager()
{
    if (m_Instance == nullptr)m_Instance = this;
}

GameManager::GameManager(GameManager* manager)
{
    if (m_Instance == nullptr)m_Instance = manager;
}

GameManager::~GameManager()
{
    for (auto& e_ : m_EndEvent)e_();
}

GameManager* GameManager::GetInstance()
{
    if (m_Instance == nullptr)m_Instance = new GameManager();

    return m_Instance;
}

InputController& GameManager::GetInput()
{
    static InputController input;
    return input;
}

GameData& GameManager::GetData()
{
    static GameData data;
    return data;
}

TimeManager& GameManager::GetTime()
{
    return *TimeManager::Instance();
}

const int GameManager::GetControlMode() const
{
    return m_Control;
}

void GameManager::ChangeControl(const int _c)
{
    switch (_c) {
    case 0:
        m_Control = Controller;
        break;
    case 1:
        m_Control = KeyMouse;
        break;
    default:
        break;
    }
}

void GameManager::SetSceneManager(AsyncSceneManager* _sceneManager)
{
    m_SceneManager = _sceneManager;
}

std::string GameManager::GetPrevScene() const
{
    return m_SceneManager->CurrentScene()->name;
}

std::string GameManager::GetBackScene() const
{
    return m_BackScene;
}

std::string GameManager::GetNextScene() const
{
    return m_NextScene;
}

void GameManager::ChangeScene(std::string _sceneName)
{
    m_NextScene = _sceneName;

    m_SceneManager->CurrentScene()->SceneEnd();
}

void GameManager::Start()
{
    if (gsGetJoyCount() > 0)
        m_Control = Controller;
    else
        m_Control = KeyMouse;
}

void GameManager::Update(float delta_time)
{
    GetInput().Update(delta_time);

#ifdef _DEBUG

    ImGui::Begin("GameManager"); {
        ImGui::SetNextTreeNodeOpen(false, ImGuiCond_Once);
        if (ImGui::TreeNode("Audio")) {
            ImGui::SliderFloat("Master Volume", &m_Audio.MasterVolume, 0.0f, 100.0f);
            ImGui::SliderFloat("SE Volume", &m_Audio.SEVolume, 0.0f, 100.0f);
            ImGui::SliderFloat("BGM Volume", &m_Audio.BGMVolume, 0.0f, 100.0f);

            ImGui::TreePop();
        }
        ImGui::SetNextTreeNodeOpen(true, ImGuiCond_Once);
        if (ImGui::TreeNode("Time")) {
            ImGui::Text("rate:%0.2f/time:%0.2f", GetTime().StopRate(), GetTime().StopTimer());

            ImGui::TreePop();
        }
    }ImGui::End();
#endif
}

void GameManager::AddEndEvent(std::function<void()> _event)
{
    m_EndEvent.push_back(_event);
}

void GameManager::OnGameEnd()
{
    m_IsGameEnd = true;
}

bool GameManager::IsGameEnd()const
{
    return m_IsGameEnd;
}
