#include "WeaponSword.h"

#include<imgui/imgui.h>

#include"Assets.h"
#include"GameManager.h"

#include"World/World.h"
#include"Action/ActionManager.h"
#include"Action/Sword.h"

WeaponSword::WeaponSword(IWorld* _world, const GSvector3 _position)
{
    m_World = _world;
    m_Mesh = AnimatedMesh{ Mesh_Sword };
    name_ = "WeaponSword";
    tag_ = "WeaponTag";
    m_SubTag = { "PlayerAttackTag" };

    m_HandLocalMatrix.setRotation(GSquaternion::euler(-49.378f, 59.226f, 116.304f));
    m_HandLocalMatrix.setPosition(GSvector3{ 0.002f, -0.065f, 0.007 });

    m_BackLocalMatrix.setRotation(GSquaternion::euler(16.0, -90.0f, 180.0f));
    m_BackLocalMatrix.setPosition(GSvector3{ -0.2f,0.2f,-0.2f });

    collider_ = Sphere{ 0.5f ,GSvector3::up() * 0.5f };
    collider_ += Sphere{ 0.25f };
    collider_ += Sphere{ 0.25f,GSvector3::up() * 0.5f };
    collider_ += Sphere{ 0.25f,GSvector3::up() };

    m_Player = &m_World->find_actor("Player")->transform();
    transform().position(_position);
    transform().rotation(GSquaternion::euler(180.0f, 0.0f, 0.0f));
}

void WeaponSword::update(float delta_time)
{
    BaseUpdate(delta_time);
}

void WeaponSword::SetAction(ActionManager* _manager, AnimatedMesh* _mesh, Motion* _motion)
{
    if (!_manager->Add(new Sword{ m_World,this,_motion,_mesh }))die();
}
