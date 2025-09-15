#include "BoidsManager.h"

#include<imgui/imgui.h>
#include<GSgame.h>
#include<format>

BoidsManager::BoidsManager(IWorld* _world)
{
    m_World = _world;
    name_ = "BoidsManager";
    tag_ = "UnTag";

    enable_collider_ = false;
    transform().position(GSvector3::zero());
}

BoidsManager::~BoidsManager()
{
    end();
}

void BoidsManager::start()
{
}

void BoidsManager::update(float delta_time)
{
    for (auto i = m_Boids.begin(); i != m_Boids.end();) {
        if ((*i)->IsUnBoid()) {
            i = m_Boids.erase(i);
        }
        else {
            SetGroupColor(**i);
            (*i)->update(delta_time);
            ++i;
        }
    }

#ifndef _RELEASE
    ImGuiUpdate();
#endif 
}

void BoidsManager::end()
{
    for (auto& b : m_Boids) {
        b->Clear();
    }
    m_Boids.clear();
}

void BoidsManager::CreateBoid(BoidsActor* _actor)
{
    if (_actor != nullptr) {
        m_Boids.push_back(std::make_unique<BoidsController>(_actor));
        auto boids_{ m_Boids.back().get() };
        boids_->SetBoidsSize(m_MaxBoidsSize);
    }
}

int BoidsManager::TotalBoidActor() const
{
    int count{ 0 };

    for (const auto& b_ : m_Boids) {
        count += b_->GetBoidActors().size();
    }

    return count;
}

void BoidsManager::SetMaxBoidsSize(int _size)
{
    m_MaxBoidsSize = _size;
}

void BoidsManager::SetGroupColor(BoidsController& _controller)
{
    if (_controller.IsGroupColor())return;

    for (auto& c_ : M_GroupColorList) {
        if (!c_.IsUseing()) {
            c_.SetIsUsing(true);
            _controller.SetGroupColor(&c_);
            return;
        }
    }
    _controller.SetGroupColor(nullptr);
}

void BoidsManager::ImGuiUpdate()
{
#include<string>
    using namespace ImGui;
    using namespace std;

    Begin("BoidsMangager"); {
        int j = 0;
        for (auto i = m_Boids.begin(); i != m_Boids.end(); ++i) {
            auto c_{ (*i)->GetBoidActors() };
            string s{ format("Boids{:02d} : ",j) };
            s += format("{:03d}/{:03d}", c_.size(), (*i)->GetBoidMaxCount());

            (*i)->ImGuiUpdate(s);
            ++j;
        }
    }End();
}
