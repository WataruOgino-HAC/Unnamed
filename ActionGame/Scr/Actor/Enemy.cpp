#include"Enemy.h"

#include"Camera/Camera.h"

std::shared_ptr<const Actor> Enemy::M_DrawCenter{ nullptr };
const std::array<float, Enemy::M_LengthCount> Enemy::M_Lengths{ 8.0f,12.0f };
const float Enemy::M_SimpleCollideLength{ 4.0f };
const float Enemy::M_ShadowMapLength{ 16.0 + 8.0f };
const float Enemy::M_AnimatedLength{ 32.0f };
const float Enemy::M_DeadLength{ 32.0f + 16.0f };

void Enemy::SetDrawCenter(const Actor* _center)
{
    M_DrawCenter = _center->ptr();
}

void Enemy::EnemyUpdate(float delta_time)
{
    if (M_DrawCenter == nullptr)return;
    const auto& target_{ M_DrawCenter->transform() };
    const float length{ (M_DrawCenter->transform().position() - transform().position()).length() };

    for (int i = 0; i < M_Lengths.size(); ++i) {
        m_IsLengths[i] = length > M_Lengths[i];
    }

    collider_.IsSimple(length > M_SimpleCollideLength);
    m_IsShadowMap = length > M_ShadowMapLength;
    m_IsAnimated = length < M_AnimatedLength;
    if (length > M_DeadLength || gsGetKeyTrigger(GKEY_END))die();

    const auto& col_{ collider().End() };
    m_IsInScreen = gsIsSphereInsideFrustum(&col_.center, col_.radius);
}

bool Enemy::IsLength(int _num)const
{
    return (_num < M_LengthCount) ? m_IsLengths[_num] : m_IsLengths[0];
}

void Enemy::DrawUpdate(float delta_time)
{
    if (M_DrawCenter == nullptr)return;
}
