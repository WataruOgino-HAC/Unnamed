#include "Rendering/Light.h"

#include<imgui/imgui.h>

namespace {
GScolor4
ambient = { 0.1f,0.1f,0.1f,1.0f },
diffuse = { 0.2f,0.2f,0.2f,1.0f },
specular = { 1.0f,1.0f,1.0f,1.0f };
GSvector4
position = { 100.0f,100.0f,100.0f,0.0f };

}

Light::Light(IWorld* world)
{
    m_World = world;
    name_ = "Light";
    tag_ = "LightTag";

    ::ambient = { 0.1f,0.1f,0.1f,1.0f };
    ::diffuse = { 0.2f,0.2f,0.2f,1.0f };
    ::specular = { 1.0f,1.0f,1.0f,1.0f };
    ::position = { 100.0f,100.0f,100.0f,0.0f };

}

void Light::draw() const
{
#ifdef _DEBUG
    //ImGui
    ImGui::Begin("Lighting");
    ImGui::ColorEdit4("ambient", ambient, ImGuiColorEditFlags_Float);
    ImGui::ColorEdit4("diffuse", diffuse, ImGuiColorEditFlags_Float);
    ImGui::ColorEdit4("specular", specular, ImGuiColorEditFlags_Float);
    ImGui::DragFloat4("position", position);
    ImGui::End();
#endif

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, position);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHTING);

    //	Light position for Shadowmap
    GSvector3 shadow_map_light_position{ position.x,position.y,position.z };
    gsSetShadowMapLightPosition(&shadow_map_light_position);
}

void Light::set_color(GScolor4 ambient, GScolor4 diffuse, GScolor4 specular, GSvector4 position) {
    ::ambient = ambient;
    ::diffuse = diffuse;
    ::specular = specular;
    ::position = position;
}
