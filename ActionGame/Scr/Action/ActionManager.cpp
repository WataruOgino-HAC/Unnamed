#include "ActionManager.h"

#include"Action.h"
#include"Actor/Actor.h"
#include"World/World.h"
#include"UI/WeaponIcon.h"
#include"UI/UI.h"
#include"Assets.h"
#include"Collision/AttackCollider.h"
#include"Rendering/Effect.h"

ActionManager::ActionManager(IWorld* _world)
{
    Add(new Action());
    m_World = _world;
}

ActionManager::~ActionManager()
{
    End();
}

void ActionManager::SumonUI(IWorld* _world)
{
    m_Weapon = new WeaponIcon{ m_Actions,&m_CurentAction,WeaponIcons,ButtonRT,ButtonLT,GSvector2{128,128} };
    m_Weapon->IsEnable(false);
    _world->add_UI(m_Weapon);
}

void ActionManager::Update(float delta_time)
{
    Action* ac_{ m_Actions[m_CurentAction] };
    if (ac_ != nullptr && !ac_->IsBrake())ac_->Update(delta_time);

    int count_{ 0 };
    for (const auto action_ : m_Actions) {
        if (action_ != nullptr)count_++;
    }
    m_Weapon->IsEnable(count_ > 1);

    Roll(delta_time);

    Remove();
}

void ActionManager::End()
{
    for (auto action_ : m_Actions)
        delete action_;
    m_Actions.clear();
}

bool ActionManager::Add(Action* _action)
{
    for (auto& act_ : m_Actions) {
        if (act_ == nullptr)continue;
        else if (act_->Name() == _action->Name()) {
            act_->PowerUP();
            delete _action;
            return false;
        }
    }

    for (auto& act_ : m_Actions) {
        if (act_ == nullptr || act_->Name() == "") {
            delete act_;
            act_ = _action;
            _action->Start();
            _action->Close();
            return true;
        }
    }
    return false;
}

void ActionManager::Change(int _num, Action* _action)
{
    if (m_Actions.size() < _num)
        Add(_action);
    else {
        delete m_Actions[_num];
        m_Actions[_num] = _action;
    }

    _action->Start();
    _action->Close();
}

bool ActionManager::Skill(Action* _action, float delta_time)
{
    if (_action == nullptr || _action->Name() == "Punch") {
        return false;
    }
    else if (m_Input.State(InputController::ButtonID::Y)) {
        float deltaTime{ delta_time / 60.0f };
        m_SkillTimer += deltaTime;
        m_Weapon->Charge(m_SkillTimer / M_SkillTime);

        if (m_SkillTimer >= M_SkillTime) {
            _action->PowerDown();
            m_SkillCount += 1;
            m_SkillTimer = 0.0f;
        }
        else {
            return true;
        }
    }

    if (m_Input.Detach(InputController::ButtonID::Y) || (_action != nullptr && _action->IsBrake())) {
        // EXPLOSION!!
        if (m_World != nullptr && m_SkillCount > 0) {
            const GSvector3& pos_{ m_World->find_actor("Player")->transform().position() };
            m_World->add_actor(new AttackCollider{ m_World,
                Spheres{Sphere{8.0f,pos_}},
                "PlayerAttackTag","WeaponSkill","PlayerTag",30.0f,0.0f,16.0f * m_SkillCount
                }
            );
            Effect::Play(EffectID::Explosion_L, pos_ + GSvector3::up(), GSquaternion::identity(), GSvector3::one() * 2.0f);
            gsPlaySE(SE_ExplosionDeep);
            m_Input.SetVibration(GSvector2::one(), 0.5f);
        }
        m_SkillCount = 0;
        m_SkillTimer = 0.0f;
        m_Weapon->Charge(1.0f);
    }

    return false;
}

void ActionManager::Roll(float delta_time)
{
    if (IsAction()) {
        return;
    }

    const auto& a_{ m_Actions };
    int& c_{ m_CurentAction };
    auto prevAction{ a_[c_] };
    int add_{ 0 };

    if (Skill(prevAction, delta_time))return;
    else if (prevAction == nullptr || prevAction->IsBrake())add_ = +1;

    //  change
    if (m_Input.Trigger(InputController::RT))add_ = +1;
    else if (m_Input.Trigger(InputController::LT))add_ = -1;

    //  rolling
    bool isChange{ false };
    if (isChange = (add_ > 0)) {
        do {
            c_ += 1;
            if (c_ >= a_.size())c_ = 0;
        } while (a_[c_] == nullptr);
    }
    else if (isChange = (add_ < 0)) {
        do {
            c_ -= 1;
            if (c_ < 0)c_ = a_.size() - 1;
        } while (a_[c_] == nullptr);
    }

    if (!isChange)return;
    m_Weapon->SetParam("Rotation", nullptr);
    if (prevAction != nullptr) prevAction->Close();
    a_[c_]->Open();
}

bool ActionManager::IsAction()const
{
    return m_IsAction;
}

void ActionManager::IsAction(bool _flag)
{
    m_IsAction = _flag;
}

bool ActionManager::IsMove() const
{
    return m_IsMove;
}

void ActionManager::IsMove(bool _flag)
{
    m_IsMove = _flag;
}

void ActionManager::Reset()
{
    for (auto& i : m_Actions)
        if (i != nullptr) i->Reset();
}

void ActionManager::Reset(int _Num)
{
    if (_Num < m_Actions.size() && m_Actions[_Num] == nullptr)return;

    m_Actions[_Num]->Reset();
}

void ActionManager::Reset(std::string _Name)
{
    Reset(GetNum(_Name));
}

std::vector<const std::string*> ActionManager::GetName()const
{
    std::vector<const std::string*> names_;

    for (const auto a_ : m_Actions) {
        std::string name_ = a_ == nullptr ? "Punch" : a_->Name();
        names_.push_back(&name_);
    }

    return names_;
}

const std::string ActionManager::CurrentName() const
{
    const auto action_{ m_Actions[m_CurentAction] };
    return action_ == nullptr ? "" : action_->Name();
}

bool ActionManager::IsGet(const std::string& _name) const
{
    for (const auto a_ : m_Actions) {
        if (a_ != nullptr && a_->Name() == _name)
            return true;
    }
    return false;
}

int ActionManager::GetNum(std::string _Name)
{
    int num_{ 0 };
    for (auto action_ : m_Actions) {
        if (action_->Name() == _Name)
            return num_;
        num_++;
    }
    return -1;
}

void ActionManager::Remove()
{
    for (auto i = m_Actions.begin(); i != m_Actions.end();) {
        if ((*i) != nullptr && (*i)->IsBrake()) {
            delete* i;
            i = m_Actions.erase(i);
            //m_Actions.push_back(nullptr);
        }
        else {
            ++i;
        }
    }

    const auto count_{ 3 - m_Actions.size() };
    if (count_ > 0) {
        for (int i = 0; i < count_; ++i)
            m_Actions.push_back(nullptr);
    }
}
