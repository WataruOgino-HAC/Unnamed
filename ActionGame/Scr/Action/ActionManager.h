#ifndef ACTION_MANAGER_H_
#define ACTION_MANAGER_H_

#include<vector>
#include<string>
#include<GameManager.h>

class IWorld;
class Action;
class WeaponIcon;

class ActionManager {
public:
    ActionManager(IWorld* _world);
    ~ActionManager();

    void SumonUI(IWorld* _world);

    void Update(float delta_time);
    void End();

    bool Add(Action* _action);
    void Change(int _num, Action* _action);

    bool Skill(Action* _action,float delta_time);
    void Roll(float delta_time);

    bool IsAction()const;
    void IsAction(bool _flag);

    bool IsMove()const;
    void IsMove(bool _flag);

    void Reset();
    void Reset(int _Num);
    void Reset(std::string _Name);

    std::vector<const std::string*> GetName()const;
    const std::string CurrentName()const;

    bool IsGet(const std::string& _name)const;

private:
    int GetNum(std::string _Name);

    void Remove();

private:
    IWorld* m_World{ nullptr };
    std::vector<Action*> m_Actions{ 3,nullptr };

    bool m_IsAction{ false };
    bool m_IsMove{ false };

    int m_CurentAction{ 0 };

    WeaponIcon* m_Weapon{ nullptr };

    float m_SkillTimer{ 0.0f };
    const float M_SkillTime{ 0.5f };
    int m_SkillCount{ 0 };

    InputController& m_Input{ GameManager::GetInput() };

};

#endif
