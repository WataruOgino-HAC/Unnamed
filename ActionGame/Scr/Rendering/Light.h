#ifndef LIGHT_H_
#define LIGHT_H_

#include"Actor/Actor.h"

class Light :public Actor {
public:
	Light(IWorld* world);

	virtual void 
		draw()const override;

    void set_color(
        GScolor4 ambient,
        GScolor4 diffuse,
        GScolor4 specular,
        GSvector4 position = { 100.0f,100.0f,100.0f,0.0f });

};

#endif
