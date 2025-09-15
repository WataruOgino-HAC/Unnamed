#ifndef WORLD_H_
#define WORLD_H_

#include"IWorld.h"

#include"Camera/Camera.h"
#include"Actor/ActorManager.h"
#include"UI/UIManager.h"
#include"Rendering/InstancingManager.h"

#include<gslib.h>

class World :public IWorld {
public:
    World();
    ~World();

    void load();
    void start();
    void update(float delta_time);
    void draw() const;

    void fowardDraw()const;
    void backDraw()const;

    // カメラの描画
    void draw_camera() const;
    // ライトの描画
    void draw_light() const;
    // shadow map
    void draw_shadowmap()const;
    // スカイボックスの描画
    void draw_skybox() const;
    // オクツリーの描画
    void draw_field() const;
    // 不透明の描画
    void draw_opaque() const;
    // 半透明の描画
    void draw_transparent() const;
    // 遅延描画
    void late_draw() const;
    // GUIの描画
    void draw_gui() const;

    void clear();
    void add_camera(Camera* camera);
    void add_light(Actor* light);
    void add_field(Field* field);

    virtual void add_actor(Actor* actor)override;
    virtual void add_actor(pActor actor)override;
    virtual void add_UI(UI* _ui)override;

    virtual pActor find_actor(const std::string& name)const override;
    virtual UI* find_UI(const std::string& _name)const override;
    virtual std::vector<pActor> find_actor_with_tag(const std::string& tag)const override;

    virtual int count_actor()const override;
    virtual int count_actor_with_tag(const std::string& tag)const override;

    virtual void send_message(const std::string& message, void* param = nullptr)override;

    virtual bool is_alive_actor(pActor _actor)const override;

    static void shadow_map_callback(void* param, const GSmatrix4*, const GSmatrix4*);

    virtual InstancingManager* instancing() override;
    virtual Camera* camera()override;
    virtual Actor* light()override;
    virtual Field* field()override;

    World(const World& other) = delete;
    World& operator=(const World& other) = delete;

private:
    ActorManager actors_;
    UIManager m_UIs;

    Actor* light_{ nullptr };
    Camera* camera_{ nullptr };
    Field* field_{ nullptr };

    InstancingManager* m_Instancing{ InstancingManager::Get() };

    bool m_IsStart{ false };
};

#endif
