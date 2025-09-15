#ifndef STRING_TEXTURE_H_
#define STRING_TEXTURE_H_

#include"UI/UI.h"

#include<vector>

class StringTexture :public UI {
public:
    StringTexture() = default;

    virtual void Draw()const override;
    virtual void Draw2D(const std::string& _text, const GSvector2* _posi, const GScolor* _color = nullptr, const GSvector2* _scale = nullptr, GSfloat _rota = 0.0f)const;
    virtual void Draw3D(const std::string& _text, const GSvector3* _posi, const GScolor* _color = nullptr, const GSvector2* _scale = nullptr, GSfloat _rota = 0.0f)const;

    virtual void SetText(const std::string& _text);
    virtual GSvector2 GetCenter(const std::string& _text)const;
    virtual GSvector2 GetCenter()const;

    float Length()const;

protected:
    virtual std::vector<std::string> GetBaseText()const = 0;
    virtual GSrect GetRect(const char& cha)const;

protected:
    UIParam m_Param{};

    std::string m_text{ "" };

    int
        m_width{ 32 },
        m_Height{ 32 };
};

#endif
