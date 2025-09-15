#ifndef LINE_H_
#define LINE_H_

#include<gslib.h>
#include"Ray.h"

class Line {
public:
    Line() = default;
    Line(const GSvector3& start, const GSvector3& end) :
        start{ start }, end{ end } {}
    Line(const Ray& ray, const float length) {
        start = ray.position;
        end = start + (ray.direction.normalized() * length);
    }

    /*void Draw()const {
        glColor3f(1.0f, 1.0f, 1.0f);
        glLineWidth(1.0f);
        glBegin(GL_LINES); {
            glVertex3f(start.x, start.y, start.z);
            glVertex3f(end.x, end.y, end.z);
        }glEnd();
    }*/

public:
    GSvector3
        start{ 0.0f,0.0f,0.0f },
        end{ 0.0f,0.0f,0.0f };
};

#endif
