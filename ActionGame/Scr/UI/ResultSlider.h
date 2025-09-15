#ifndef RESULT_SLIDER_H_
#define RESULT_SLIDER_H_

#include"Slider.h"

class ResultSlider :public Slider {
private:
    enum Texture {
        Field,
        Slider1,
        Slider2,
    };

public:
    ResultSlider() = default;
    ResultSlider(GSuint _field, GSuint _slider1, GSuint _slider2, GSvector2 _pos, GSvector2 _scale = { 1.0f,1.0f }, float _rot = 0.0f);

    virtual void SetCenter(const GSvector2& _pos)override;

    virtual void Start()override;
    virtual void Update(float delta_time)override;

private:
    float m_FlontValue{ 0.0f };
};

#endif
