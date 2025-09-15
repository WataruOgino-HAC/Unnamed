#include "ActorManager.h"
#include"Actor.h"

#include"gslib.h"

ActorManager::~ActorManager()
{
    clear();
}

void ActorManager::add(Actor* actor)
{
    actors_.push_back(pActor{ actor });
}

void ActorManager::add(pActor actor)
{
    actors_.push_back(actor);
}

void ActorManager::load()
{
    for (auto& actor : actors_) {
        actor->load();
    }
}

void ActorManager::start()
{
    for (auto& actor : actors_) {
        actor->start();
    }
}

void ActorManager::update(float delta_time)
{
    for (auto& actor : actors_) {
        actor->update(delta_time);
    }
}

void ActorManager::late_update(float delta_time)
{
    for (auto& actor : actors_) {
        actor->late_update(delta_time);
    }

}

void ActorManager::draw() const
{
    for (auto& actor : actors_) {
        actor->draw();
    }
}

void ActorManager::draw_shadow_map() const
{
    for (auto& actor : actors_) {
        actor->draw_shadow_map();
    }
}

void ActorManager::draw_transparent() const
{
    for (auto& actor : actors_) {
        actor->draw_transparent();
    }
}

void ActorManager::late_draw() const
{
    for (auto& actor : actors_) {
        actor->late_draw();
    }
}

void ActorManager::draw_gui() const
{
    for (auto& actor : actors_) {
        actor->draw_gui();
    }
}

void ActorManager::collide()
{
    for (auto i = actors_.begin(); i != actors_.end(); ++i) {
        for (auto j = std::next(i); j != actors_.end(); ++j) {
            (*i)->collide(**j);
        }
    }
}

void ActorManager::remove()
{
    for (auto i = actors_.begin(); i != actors_.end();) {
        if ((*i)->is_dead()) {
            (*i)->end();
            i = actors_.erase(i);
        }
        else {
            ++i;
        }
    }
}

pActor ActorManager::find(const std::string& name) const
{
    for (auto& actor : actors_) {
        if ((actor)->name() == name) {
            return actor;
        }
    }
    return nullptr;
}

std::vector<pActor> ActorManager::find_with_tag(const std::string& tag) const
{
    std::vector<pActor>result;
    for (auto& actor : actors_) {
        if (actor->tag() == tag) {
            result.push_back(actor);
        }
        else {
            for (const auto& tag_ : actor->tags()) {
                if (tag == tag_) {
                    result.push_back(actor);
                    break;
                }
            }
        }
    }
    return result;
}

int ActorManager::count() const
{
    return (int)actors_.size();
}

int ActorManager::count_with_tag(const std::string& tag) const
{
    return find_with_tag(tag).size();
}

void ActorManager::send_message(const std::string& message, void* param)
{
    for (auto& actor : actors_) {
        actor->handle_message(message, param);
    }
}

bool ActorManager::is_Alive(pActor _actor)const
{
    if (_actor == nullptr)return false;

    for (auto& actor : actors_) {
        if (_actor == actor)return actor->is_dead();
    }
    return false;
}

void ActorManager::clear()
{
    /*for (auto actor : actors_) {
        delete actor;
    }*/
    actors_.clear();
}
