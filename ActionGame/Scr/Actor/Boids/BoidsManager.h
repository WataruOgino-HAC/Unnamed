#ifndef BOIDS_MANAGER_H_
#define BOIDS_MANAGER_H_

#include"Actor/Actor.h"

#include<GScolor.h>
#include<vector>
#include<list>
#include<array>
#include"BoidsController.h"
#include"BoidsColor.h"

class BoidsManager :public Actor {

public:
    BoidsManager(IWorld* _world);
    ~BoidsManager();

    virtual void start()override;
    virtual void update(float delta_time)override;
    virtual void end();

    void CreateBoid(BoidsActor* _actor);
    int TotalBoidActor()const;

    void SetMaxBoidsSize(int _size);

private:
    void SetGroupColor(BoidsController& _controllerNum);

    void ImGuiUpdate();

private:
    std::list<std::unique_ptr<BoidsController>> m_Boids;

    int m_MaxBoidsSize{ 16 };

    std::array<BoidsColor, 12> M_GroupColorList{
        BoidsColor{1.0f,0.0f,0.0f,1.0f},
        BoidsColor{0.0f,1.0f,0.0f,1.0f},
        BoidsColor{0.0f,0.0f,1.0f,1.0f},
        BoidsColor{1.0f,1.0f,0.0f,1.0f},
        BoidsColor{1.0f,0.0f,1.0f,1.0f},
        BoidsColor{0.0f,1.0f,1.0f,1.0f},
        BoidsColor{1.0f,0.5f,0.0f,1.0f},
        BoidsColor{1.0f,0.0f,0.5f,1.0f},
        BoidsColor{0.5f,1.0f,0.0f,1.0f},
        BoidsColor{0.0f,1.0f,0.5f,1.0f},
        BoidsColor{0.5f,0.0f,1.0f,1.0f},
        BoidsColor{0.0f,0.5f,1.0f,1.0f}
    };
};

#endif
