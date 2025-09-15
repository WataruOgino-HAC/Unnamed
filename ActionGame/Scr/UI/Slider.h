#ifndef SLIDER_H_ 
#define SLIDER_H_

#include"UI/UI.h"

#include<vector>
#include<gslib.h>

class Slider :public UI {
public:
    Slider() = default;
    Slider(GSuint _fieldID, GSuint _coverID, GSuint _knobID, GSvector2 _position, GSvector2 _scale = GSvector2{ 1.0f,1.0f }, float _rotation = 0.0f, const GScolor4 _color = { 1.0f,1.0f,1.0f,1.0f });
    Slider(GSuint _fieldID, GSuint _coverID, GSvector2 _position, GSvector2 _scale = GSvector2{ 1.0f,1.0f }, float _rotation = 0.0f, const GScolor4 _color = { 1.0f,1.0f,1.0f,1.0f });

    virtual void SetCenter(const GSvector2& _pos)override;

protected:
    void MainUpdate(float delta_time);

    void Initialize(const GSvector2& _position, const GSvector2& _scale = { 1.0f,1.0f }, float _rotation = 0.0f);

public:
    virtual void Update(float delta_time)override;
    virtual void Draw()const override;

    float& Value();
    float Value()const;

protected:
    std::vector<UIParam>m_Texture;

    float m_Value{ 0.0f };

    enum Texture
    {
        Field,
        Gauge,
        Knob,
    };
};

#endif
