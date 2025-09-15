#include "UIManager.h"

#include"UI/UI.h"

UIManager::~UIManager()
{
    Clear();
}

void UIManager::Add(UI* _ui)
{
    m_UI.push_back(std::unique_ptr<UI>{_ui});
}

void UIManager::Start()
{
    for (auto& ui_ : m_UI)
        ui_->Start();
}

void UIManager::Update(float delta_time)
{
    for (auto& ui_ : m_UI)
        ui_->Update(delta_time);
}

void UIManager::Draw() const
{
    for (auto& ui_ : m_UI)
        ui_->Draw();
}

void UIManager::Remove()
{
    for (auto i = m_UI.begin(); i != m_UI.end();) {
        if ((*i)->IsDelete()) {
            //delete* i;
            i = m_UI.erase(i);
        }
        else
        {
            ++i;
        }
    }
}

UI* UIManager::Find(const std::string& name) const
{
    for (auto& ui_ : m_UI) {
        if (ui_->Name() == name)
            return ui_.get();
    }
    return nullptr;
}

void UIManager::Clear()
{
    //for (auto& ui_ : m_UI)
        //delete ui_;

    m_UI.clear();
}
