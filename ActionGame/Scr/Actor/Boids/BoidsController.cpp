#include "BoidsController.h"

#include"BoidsActor.h"

#include<imgui/imgui.h>
#include"BoidsColor.h"

using State = BoidsActor::State;

BoidsController::BoidsController(BoidsList others)
{
    for (auto& boid_ : others) {
        m_Boid.push_back(boid_);
        boid_->InGroups(this);
    }
    m_Position = others.front()->transform().position();
}

BoidsController::BoidsController(BoidsActor* other)
{
    m_Boid.clear();

    m_Boid.push_back(other);

    other->InGroups(this);
    m_Position = other->transform().position();
}

BoidsController::~BoidsController()
{
    if (m_GroupColor != nullptr)m_GroupColor->SetIsUsing(false);
    Clear();
}

void BoidsController::update(float delta_time)
{
    m_Position = (m_Boid.size() > 0) ? m_Boid.back()->transform().position() : GSvector3::zero();
    m_Radius = 0.0f;

    for (auto i = m_Boid.begin(); i != m_Boid.end();) {
        if ((*i)->GetParent() != this || (*i)->is_dead()) {
            i = m_Boid.erase(i);
        }
        else {
            if ((*i)->IsOverMove()) {
                BoidUpdate(i, delta_time);

                (*i)->is_enable((*i)->transform().position().distance(m_Position) <= 8.0f);
            }
            ++i;
        }
    }
}

bool BoidsController::IsTogether(GSvector3* _pos)
{
    for (auto b : m_Boid) {
        if (b->IsTogehter()) {
            if (_pos != nullptr)(*_pos) = b->transform().position();
            return true;
        }
    }
    return false;
}

bool BoidsController::Add(BoidsActor* _other)
{
    if (m_BoidsCount <= m_Boid.size())return false;

    m_Boid.push_back(_other);
    _other->InGroups(this);

    return true;
}

bool BoidsController::Add(BoidsController* others)
{
    const unsigned int
        isize_{ m_Boid.size() },
        oSize_{ others->GetBoidActors().size() };

    if (isize_ <= GetBoidMaxCount() && isize_ >= oSize_ &&
        isize_ + oSize_ <= GetBoidMaxCount())
    {
        for (auto boids : others->GetBoidActors()) {
            m_Boid.push_back(boids);
            boids->InGroups(this);
        }
        return true;
    }

    return false;
}

void BoidsController::Delete(BoidsActor* _target)
{
    for (auto i = m_Boid.begin(); i != m_Boid.end(); i++) {
        if ((*i) == _target) {
            m_Boid.erase(i);
            break;
        }
    }
}

void BoidsController::Delete()
{
    for (auto b : m_Boid) {
        b->die();
    }
}

void BoidsController::Clear()
{
    m_Boid.clear();
}

bool BoidsController::IsUnBoid()
{
    if (m_Boid.size() <= 1) {
        for (auto b : m_Boid) {
            b->OutGroups();
        }
        return true;
    }
    else {
        return false;
    }
}

GSvector3 BoidsController::GetPosition()const
{
    return m_Position;
}

BoidsList BoidsController::GetBoidActors() const
{
    return m_Boid;
}

BoidsList& BoidsController::GetBoidActors()
{
    return m_Boid;
}

void BoidsController::SetBoidsSize(int _size)
{
    if (!m_IsChengedSize)m_BoidsCount = _size;
    m_IsChengedSize = true;
}

int BoidsController::GetBoidMaxCount() const
{
    return m_BoidsCount;
}

void BoidsController::SetGroupColor(BoidsColor* _color)
{
    m_GroupColor = _color;
}

GScolor BoidsController::GetGroupColor() const
{
    return IsGroupColor() ? m_GroupColor->Color() : GScolor4{ 0.0f,0.0f,0.0f,1.0f };
}

bool BoidsController::IsGroupColor() const
{
    return m_GroupColor != nullptr;
}

bool BoidsController::IsInBoids(const Actor* _actor) const
{
    for (const auto b : m_Boid) {
        if (b == _actor)return true;
    }
    return false;
}

int BoidsController::InBoids(const BoidsActor* _actor) const
{
    int j = 0;
    for (auto i = m_Boid.begin(); i != m_Boid.end(); ++i) {
        if (_actor == *i)return j;
        j++;
    }
    return -1;
}

void BoidsController::ImGuiUpdate(std::string _text)
{
    using namespace ImGui;
    using namespace std;

    if (TreeNode(_text.c_str())) {
        const auto color_{ GetGroupColor() };
        const ImVec4 ic_{ color_.r,color_.g,color_.b,color_.a };
        PushStyleColor(ImGuiCol_TabActive, ic_);
        PushStyleColor(ImGuiCol_Tab, ImVec4{ ic_.x,ic_.y,ic_.z,ic_.w - 0.5f });

        for (auto i = m_Boid.begin(); i != m_Boid.end(); ++i) {
            string text_{ "" };
            switch ((*i)->GetState())
            {
            case State::Move:
                text_ = "Move";
                break;
            case State::Attack:
                text_ = "Attack";
                break;
            case State::Damage:
                text_ = "Damage";
                break;
            default:
                break;
            }
            text_ += " " + to_string((*i)->GetLife());
            Text(text_.c_str());
        }
        TreePop();
    }
}

void BoidsController::BoidUpdate(BoidsList::iterator _actor, float delta_time)
{
    BoidsActor* actor_{ *_actor };

    const GStransform& transform{ actor_->transform() };
    const auto& param{ actor_->GetBoidParam() };
    GSvector3 vector_{ GSvector3::zero() };

    //  assistance
    GSvector3 main_{
        (!actor_->IsTogehter() && IsTogether(&main_)) ?
        (main_ - transform.position()).normalized() : GSvector3::zero()
    };

    if (actor_ != m_Boid.back()) {
        //  calc isolation
        GSvector3 isolation_{ GSvector3::zero() }; {
            for (auto i = std::next(_actor); i != m_Boid.end(); ++i) {
                const auto b_{ *i };

                GSvector3 difference_{ b_->transform().position() - transform.position() };
                float d_{ actor_->collider().GetRadius() + b_->collider().GetRadius() };
                if (main_.length() > 0.0f || actor_->IsTogehter())d_ += param.isolationLength;
                else d_ += param.dispersionLength;

                //  isolation
                if (difference_.length() < d_) {
                    float p_{ (1.0f - difference_.length() / d_) + 1.0f };
                    isolation_ = -difference_.normalized() * p_ * param.isolation;
                }
            }
        }

        //  calc coupling & boids radius
        GSvector3 coupling_{ GSvector3::zero() }; {
            const GSvector3 radius_{ GetPosition() - transform.position() }; BoidRadius(radius_.length());
            if (radius_.length() > param.couplingLength)coupling_ = radius_.normalized() * param.coupling;
            else if (radius_.length() > param.independenceLength)actor_->OutGroups();

        }
        vector_ = isolation_ + coupling_;
    }
    else if (main_.length() == 0.0f && m_TargetPos != GSvector3::zero()) {
        vector_ = m_TargetPos - actor_->transform().position();
        if (vector_.length() < 1.0f)m_TargetPos = GSvector3::zero();
    }
    else if (m_TargetPos == GSvector3::zero()) {
        const GSvector3& pos_{ actor_->transform().position() };
        const GSvector3 vec_{ gsRandf(-1.0f,1.0f),0.0f,gsRandf(-1.0f,1.0f) };
        m_TargetPos = pos_ + vec_.normalized() * gsRandf(4.0f, 8.0f);
    }

    //  calc boids vector
    vector_ += main_; vector_.y = 0.0f;
    actor_->SetBoidVector(vector_.normalized());
}

void BoidsController::BoidRadius(float _length)
{
    if (_length > m_Radius)m_Radius = _length;
}

float BoidsController::BoidRadius() const
{
    return m_Radius;
}
