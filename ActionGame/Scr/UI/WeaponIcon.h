#ifndef WEAPON_ICON_H_
#define WEAPON_ICON_H_

#include"UI/UI.h"

#include<vector>
#include<string>

#include"SoukouMinchoText.h"
#include"Assets.h"

class Action;

class WeaponIcon :public UI {
public:
    WeaponIcon(const std::vector<Action*>& _actions, int* _num, GSuint _ID, GSuint _RID, GSuint _LID, const GSvector2 _position);
    ~WeaponIcon();

    virtual void Start()override;
    virtual void Draw()const override;
    virtual void SetParam(const std::string& message, const void* param)override;

    void Charge(const float _rate);

private:
    void CalcIconPos();

    GSrect GetRect(const std::string _name)const;

private:
    const std::vector<Action*>* M_SetWeapon{ nullptr };
    std::vector<GSvector2> m_IconPos{ 3,GSvector2::zero() };

    std::vector<UIParam> m_Param{ 3, UIParam() };

    int* m_CurrentWeapon{ nullptr };
    const std::vector<std::vector<std::string>>M_WeaponList{
        {"Punch","Sword","Spear"},
        {""}
    };

    enum Textures {
        Icon,
        ButtonL,
        ButtonR,
    };

    SoukouMinchoText m_Soukou{ SoukouFont };

    bool m_IsMask{ false };
    float m_MaskRate{ 1.0f };
};

#endif // !WEAPON_ICON_H_
