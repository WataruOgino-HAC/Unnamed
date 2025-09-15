#ifndef BOID_CONTROLLER_H_
#define BOID_CONTROLLER_H_

#include"Actor/Actor.h"

#include"World/IWorld.h"
#include<vector>
#include<list>

class BoidsActor;
class BoidsColor;
using BoidsList = std::vector<BoidsActor*>;

class BoidsController {
public:
    BoidsController(BoidsList others);
    BoidsController(BoidsActor* other);
    ~BoidsController();

    void update(float delta_time);

public:
    bool Add(BoidsActor* other);
    bool Add(BoidsController* others);

    void Delete(BoidsActor* _target);
    void Delete();
    void Clear();

    bool IsUnBoid();

    bool IsTogether(GSvector3* _pos = nullptr);

    GSvector3 GetPosition()const;

    BoidsList GetBoidActors()const;
    BoidsList& GetBoidActors();

    void SetBoidsSize(int _size);
    int GetBoidMaxCount()const;

    void SetGroupColor(BoidsColor* _color);
    GScolor GetGroupColor()const;
    bool IsGroupColor()const;

    bool IsInBoids(const Actor* _actor)const;
    int InBoids(const BoidsActor* _actor)const;

    void ImGuiUpdate(std::string _text);

private:
    void BoidUpdate(BoidsList::iterator _actor, float delta_time);

    void BoidRadius(float _length);
    float BoidRadius()const;

private:
    GSvector3 m_Position{ GSvector3::zero() };
    GSvector3 m_TargetPos{ GSvector3::zero() };

    float m_Radius{ 0.0f };

    BoidsList m_Boid{};

    bool m_IsChengedSize{ false };
    int m_BoidsCount{ 32 + 16 };

    BoidsColor* m_GroupColor{ nullptr };
};

#endif
