#ifndef UI_H_
#define UI_H_

#include<gslib.h>
#include<GStransform.h>
#include<string>

class UI {
public:
    UI() = default;
    virtual ~UI() = default;

    virtual void Start();
    virtual void Update(float _deltaTime);
    virtual void Draw()const;

    virtual const GSvector2 Position()const;
    virtual void Position(const GSvector2& _pos);
    virtual GSvector2& Scale();
    virtual float& Rotation();
    virtual void SetCenter(const GSvector2& _pos);

    virtual std::string Name()const;

    bool IsEnable()const;
    void IsEnable(bool flag);

    virtual void OnDelete();
    virtual bool IsDelete()const;

    virtual void SetParam(const std::string& message, const void* param);
    virtual const void* GetParam()const;

    virtual void SetColor(const GScolor4& _color);

    void DrawSprite2D(GSuint ID, const GSvector2* pos = nullptr, const GSrect* rect = nullptr,const GSvector2* center = nullptr,const GScolor* color = nullptr,const GSvector2* scale = nullptr, float rotation = 0) const;

public:
    UI(const UI& other) = delete;
    UI& operator=(const UI&) = delete;

protected:
    struct UITransform
    {
        UITransform() = default;

        GSvector2 Position{ 0,0 };
        GSvector2 Scale{ 1.0f,1.0f };
        float Rotation{ 0.0f };
    };

    UITransform m_Transform;
    std::string m_Name{ "" };

    bool m_IsEnable{ true };
    bool m_IsDelete{ false };

    struct UIParam
    {
        GSuint ID{ 0 };
        GSrect Rect{ 0,0,64,64 };
        GSvector2 Center{ 0,0 };
        GScolor4 Color{ 1.0f,1.0f,1.0f,1.0f };
        UITransform Transform = UITransform();

        bool IsEnable{ true };

        UIParam& operator=(GSuint id);
    };

    static GSvector2 m_WindowSize;
};

#endif
