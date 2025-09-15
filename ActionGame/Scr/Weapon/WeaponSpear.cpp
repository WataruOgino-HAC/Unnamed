#include "WeaponSpear.h"

#include<imgui/imgui.h>

#include"Assets.h"
#include"World/World.h"

#include"Action/ActionManager.h"
#include"Action/Spear.h"

WeaponSpear::WeaponSpear(IWorld* _world, const GSvector3& _position)
{
    m_World = _world;
    m_Mesh = AnimatedMesh{ Mesh_Spear };
    name_ = "WeaponSpear";
    tag_ = "WeaponTag";
    m_SubTag = { "PlayerAttackTag" };

    m_Player = &m_World->find_actor("Player")->transform();
    transform().position(_position);
    transform().rotation(GSquaternion::euler(180.0f, 0.0f, 0.0f));

    collider_ = Sphere{ 0.5f,GSvector3::up()};
    collider_ += Sphere{ 0.25f,GSvector3::up()*1.25f };
    collider_ += Sphere{ 0.25f,GSvector3::up() * 0.75f };

    m_HandLocalMatrix.setRotation(GSquaternion::euler(114.0f, 0.0f, 0.0f));
    m_HandLocalMatrix.setPosition(GSvector3{ -0.010f,-0.070f,-0.020f });

    m_BackLocalMatrix.setRotation(GSquaternion::euler(0.0f, 0.0f, -152.0f));
    m_BackLocalMatrix.setPosition(GSvector3{ 0.0f,0.0f,-0.190f });
}

void WeaponSpear::update(float delta_time)
{
    BaseUpdate(delta_time);
}

void WeaponSpear::SetAction(ActionManager* _manager, AnimatedMesh* _mesh, Motion* _motion)
{
    if (!_manager->Add(new Spear{ m_World,this,_motion,_mesh }))die();
}
