#ifndef ACTOR_MANAGER_H_
#define ACTOR_MANAGER_H_

#include<list>
#include<vector>
#include<string>
#include<gslib.h>
#include"pActor.h"

class ActorManager {
public:
    ActorManager() = default;
    ~ActorManager();

    void add(Actor* actor);
    void add(pActor actor);

    void load();
    void start();
    void update(float delta_time);
    void late_update(float delta_time);

    void draw()const;
    void draw_shadow_map()const;
    void draw_transparent()const;
    void late_draw()const;
    void draw_gui()const;

    void collide();
    void remove();

    pActor find(const std::string& name)const;
    std::vector<pActor> find_with_tag(const std::string& tag)const;

    int count()const;
    int count_with_tag(const std::string& tag)const;

    void send_message(const std::string& message, void* param);

    bool is_Alive(pActor _actor)const;

    void clear();

    ActorManager(const ActorManager& other) = delete;
    ActorManager& operator=(const ActorManager& other) = delete;

private:
    std::list<pActor>actors_;
};

#endif
