#include "WeaponIcon.h"

#include"Action/Action.h"
#include"Tween/Tween.h"

using namespace std;

WeaponIcon::WeaponIcon(const std::vector<Action*>& _actions, int* _num, GSuint _ID, GSuint _RID, GSuint _LID, const GSvector2 _position)
{
    m_Name = "WeaponIcon";
    M_SetWeapon = &_actions;
    m_CurrentWeapon = _num;

    m_Param[Icon].ID = _ID;
    m_Param[ButtonL].ID = _LID;
    m_Param[ButtonR].ID = _RID;

    m_Transform.Position = _position;

    auto texture_{ gsGetTexture(_LID) };
    m_Param[ButtonL].Center = { (float)texture_->dwWidth,(float)texture_->dwHeight };
    texture_ = { gsGetTexture(_RID) };
    m_Param[ButtonR].Center = { 0,(float)texture_->dwHeight };

    m_Param[ButtonL].Transform.Scale = m_Param[ButtonR].Transform.Scale = GSvector2::one() * 0.2f;
}

WeaponIcon::~WeaponIcon()
{

}

void WeaponIcon::Start()
{
    CalcIconPos();
    Tween::Complete();

    m_Param[ButtonR].Transform.Position = m_IconPos[1] - GSvector2::one() * (gsSqrt(64) - 32) + GSvector2{ 16,0 };
    m_Param[ButtonL].Transform.Position = m_IconPos[2] - GSvector2::one() * (gsSqrt(64) - 32);
}

void WeaponIcon::Draw() const
{
    if (!IsEnable())return;

    auto weapons_{ M_SetWeapon->data() };
    if (m_CurrentWeapon == nullptr || M_SetWeapon == nullptr)return;

    const auto& p_{ m_Param[Icon] };
    const auto& t_{ m_Transform };
    const auto size_{ M_SetWeapon->size() };

    for (int i = 0; i < size_; ++i) {
        const auto weapon{ weapons_[i] };
        string name = "Punch";
        if (weapon != nullptr)name = weapon->Name();
        GSrect rec_{ GetRect(name) };

        DrawSprite2D(p_.ID, &m_IconPos[i], &rec_, &p_.Center, &p_.Color, &t_.Scale, t_.Rotation);

        //  draw mask
        if (m_IsMask && weapon == weapons_[*m_CurrentWeapon]) {
            const GSrect mask_{ 640 - 64,640 - 64,640,640 - 64 * m_MaskRate };
            const GScolor color_{ 1.0f,1.0f,1.0f,0.5f };
            DrawSprite2D(p_.ID, &m_IconPos[i], &mask_, nullptr, &color_, &t_.Scale, t_.Rotation);
        }

        //  draw get count
        if (weapon != nullptr)m_Soukou.Draw2D(to_string(weapon->GetCount()), &m_IconPos[i]);
    }

    //  for Button
    for (int i = 0; i < m_Param.size(); ++i) {
        if (i == Icon)continue;

        const auto& p{ m_Param[i] };
        const auto t{ p.Transform };
        DrawSprite2D(p.ID, &t.Position, nullptr, &p.Center, &p.Color, &t.Scale, t.Rotation);
    }
}

void WeaponIcon::SetParam(const std::string& message, const void* param)
{
    if ("Rotation")CalcIconPos();
}

void WeaponIcon::Charge(const float _rate)
{
    m_MaskRate = _rate;
    m_IsMask = (m_MaskRate < 1.0f);
}

void WeaponIcon::CalcIconPos()
{
    const auto size_{ M_SetWeapon->size() };
    const int current{ *m_CurrentWeapon };

    const float o{ 360.0f / size_ };
    const float l{ -90.0f + -current * o };

    for (int i = 0; i < size_; ++i) {
        if (m_IconPos.size() < size_)m_IconPos.push_back(GSvector2::zero());

        const float r{ o * i + l };
        const GSvector2 vec{ gsCos(r),gsSin(r) };
        GSvector2 pos{ m_Transform.Position + (vec * 64.0f) };

        Tween::Vector2(m_IconPos[i], pos, (0.1f * 60.0f), [=](GSvector2 _pos) {m_IconPos[i] = _pos; });
    }
}

GSrect WeaponIcon::GetRect(const std::string _name)const
{
    const auto& list_{ M_WeaponList };
    const float w_{ 64 }, h_{ 64 };

    for (int i = 0; i < list_.size(); ++i) {
        for (int j = 0; j < list_[i].size(); ++j) {
            if (list_[i][j] == _name) {
                return GSrect{ j * w_,i * h_,(j + 1) * w_,(i + 1) * h_ };
            }
        }
    }

    return GSrect{ 0,0,32,32 };
}
