#ifndef IWORLD_H_
#define IWORLD_H_

#include<string>
#include<vector>
#include<gslib.h>
#include<Actor/pActor.h>

class InstancingManager;
class Camera;
class UI;
class Field;

class IWorld {
public:
    virtual ~IWorld() = default;

    virtual void add_actor(Actor* actor) = 0;
    virtual void add_actor(pActor actor) = 0;
    virtual void add_UI(UI* _ui) = 0;

    virtual	pActor find_actor(const std::string& name)const = 0;
    virtual	UI* find_UI(const std::string& name)const = 0;

    virtual std::vector<pActor> find_actor_with_tag(const std::string& tag)const = 0;

    virtual int count_actor()const = 0;
    virtual int count_actor_with_tag(const std::string& tag)const = 0;

    virtual void send_message(const std::string& message, void* param = nullptr) = 0;

    virtual bool is_alive_actor(pActor _actor)const = 0;

    virtual InstancingManager* instancing() = 0;
    virtual Field* field() = 0;
    virtual Camera* camera() = 0;
    virtual Actor* light() = 0;
};

#endif
