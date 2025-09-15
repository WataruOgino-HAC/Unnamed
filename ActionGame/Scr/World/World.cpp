#include "World.h"

#include<GSeffect.h>

#include"Rendering/Field.h"
#include"Actor/Actor.h"
#include"UI/UI.h"
#include"Actor/Enemy.h"
#include"Assets.h"

World::World()
{
}

World::~World()
{
    clear();

    m_Instancing->Clear();
}

void World::load()
{
    actors_.load();
}

void World::start()
{
    actors_.start();
    m_UIs.Start();
    camera_->start();

    Enemy::SetDrawCenter(find_actor("Player").get());
    m_IsStart = true;
}

void World::update(float delta_time)
{
    m_UIs.Remove();
    field_->update(delta_time);
    actors_.update(delta_time);
    m_UIs.Update(delta_time);

    actors_.remove();

    actors_.collide();
    actors_.late_update(delta_time);

    camera_->update(delta_time);
    light_->update(delta_time);

    gsUpdateEffect(delta_time);
}

void World::draw() const
{
    fowardDraw();
    backDraw();
}

void World::fowardDraw() const
{
    draw_camera();

    draw_light();

    draw_shadowmap();

    draw_skybox();
    draw_field();

    draw_opaque();

    gsDrawEffect();

    draw_transparent();

    late_draw();
}

void World::backDraw() const
{
    draw_gui();
}

// カメラの描画
void World::draw_camera() const {
    camera_->draw();

    gsSetEffectCamera();
}
// ライトの描画
void World::draw_light() const {
    light_->draw();
}
void World::draw_shadowmap() const
{
    gsDrawShadowMap(World::shadow_map_callback, (void*)this);
}
// スカイボックスの描画
void World::draw_skybox() const {
    field_->draw_skybox();
}
// オクツリーの描画
void World::draw_field() const {
    field_->draw_field();
}
// 不透明の描画
void World::draw_opaque() const {
    actors_.draw();

    m_Instancing->Draw();
}
// 半透明の描画
void World::draw_transparent() const {
    actors_.draw_transparent();
}
// 遅延描画
void World::late_draw() const {
    actors_.late_draw();
}
// GUIの描画
void World::draw_gui() const {
    actors_.draw_gui();
    m_UIs.Draw();
    camera_->draw_gui();
}

void World::clear()
{
    actors_.clear();
    m_UIs.Clear();

    delete camera_;
    camera_ = nullptr;

    delete light_;
    light_ = nullptr;

    delete field_;
    field_ = nullptr;

    m_Instancing->Clear();

    m_IsStart = false;
}

void World::add_camera(Camera* camera)
{
    delete camera_;
    camera_ = camera;
}

void World::add_light(Actor* light)
{
    delete light_;
    light_ = light;
}

void World::add_field(Field* field)
{
    delete field_;
    field_ = field;
}

void World::add_actor(Actor* actor)
{
    actors_.add(actor);

    if (m_IsStart)actor->start();
}

void World::add_actor(pActor actor)
{
    actors_.add(actor);

    if (m_IsStart)actor->start();
}

void World::add_UI(UI* _ui)
{
    m_UIs.Add(_ui);

    if (m_IsStart)_ui->Start();
}

std::shared_ptr<Actor> World::find_actor(const std::string& name) const
{
    return actors_.find(name);
}

UI* World::find_UI(const std::string& _name) const
{
    return m_UIs.Find(_name);
}

std::vector<pActor> World::find_actor_with_tag(const std::string& tag) const
{
    return actors_.find_with_tag(tag);
}

int World::count_actor() const
{
    return actors_.count();
}

int World::count_actor_with_tag(const std::string& tag) const
{
    return actors_.count_with_tag(tag);
}

void World::send_message(const std::string& message, void* param)
{
    actors_.send_message(message, param);
}

bool World::is_alive_actor(pActor _actor) const
{
    return  actors_.is_Alive(_actor);
}

void World::shadow_map_callback(void* param, const GSmatrix4*, const GSmatrix4*)
{
    World* self = (World*)param;

    self->actors_.draw_shadow_map();
    self->instancing()->DrawShadowMap();
}

InstancingManager* World::instancing()
{
    return m_Instancing;
}

Camera* World::camera() {
    return camera_;
}

Actor* World::light()
{
    return light_;
}

Field* World::field()
{
    return field_;
}
