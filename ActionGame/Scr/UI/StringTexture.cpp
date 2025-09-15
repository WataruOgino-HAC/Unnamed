#include "StringTexture.h"

using namespace std;

void StringTexture::Draw() const
{
    const UITransform t_{ m_Transform };
    const GSvector2& pos_{ t_.Position };

    for (int i = 0; i < m_text.size(); i++) {
        const GSrect rect_{ GetRect(m_text[i]) };
        const GSvector2 pos{
            pos_.x + i * m_width * t_.Scale.x * cosf(t_.Rotation),
            pos_.y + i * m_Height * t_.Scale.y * sinf(t_.Rotation)
        };

        DrawSprite2D(m_Param.ID, &pos, &rect_, nullptr, &m_Param.Color, &t_.Scale, t_.Rotation);
    }
}

void StringTexture::Draw2D(const std::string& _text, const GSvector2* _posi, const GScolor* _color, const GSvector2* _scale, GSfloat _rota) const
{
    const UITransform t_{ m_Transform };
    const GSvector2* pos_ = (_posi == nullptr) ? &t_.Position : _posi;
    const GSvector2* sca_ = (_scale == nullptr) ? &t_.Scale : _scale;
    const GScolor* col_ = (_color == nullptr) ? &m_Param.Color : _color;

    for (int i = 0; i < _text.size(); i++) {
        const GSrect rect_{ GetRect(_text[i]) };
        const GSvector2 pos{
             pos_->x + i * m_width * sca_->x * cosf(_rota),
             pos_->y + i * m_Height * sca_->y * sinf(_rota)
        };

        DrawSprite2D(m_Param.ID, &pos, &rect_, nullptr, col_, sca_, _rota);
    };
}

void StringTexture::Draw3D(const std::string& _text, const GSvector3* _posi, const GScolor* _color, const GSvector2* _scale, GSfloat _rota) const
{
    const UITransform t_{ m_Transform };
    const GSvector3* pos_ = (_posi == nullptr) ? new GSvector3{ t_.Position,0.0f } : _posi;
    const GSvector2* sca_ = (_scale == nullptr) ? &t_.Scale : _scale;
    const GScolor* col_ = (_color == nullptr) ? &m_Param.Color : _color;

    for (int i = 0; i < _text.size(); i++) {
        const GSrect rect_{ GetRect(_text[i]) };
        const GSvector3 pos{ (pos_->x + i * m_width * sca_->x),pos_->y ,pos_->z };

        const GSrect r_{ -2.0f,-2.0f,2.0f,2.0f };

        gsDrawSprite3D(m_Param.ID, &pos, &r_, &rect_, col_, sca_, _rota);
    }
}

void StringTexture::SetText(const string& _text)
{
    m_text = _text;
}

GSvector2 StringTexture::GetCenter(const std::string& _text) const
{
    return GSvector2{ (_text.size() * m_width) / 2.0f,m_Height / 2.0f };
}

GSvector2 StringTexture::GetCenter() const
{
    return GetCenter(m_text);
}

float StringTexture::Length() const
{
    return m_text.size() * m_width;
}

GSrect StringTexture::GetRect(const char& char_) const
{
    for (int i = 0; i < GetBaseText().size(); i++) {
        for (int j = 0; j < GetBaseText()[i].size(); j++) {
            if (GetBaseText()[i][j] == char_) {
                return
                    GSrect{
                    (float)(j * m_width),(float)(i * m_Height),
                    (float)((j + 1) * m_width),(float)((i + 1) * m_Height)
                };
            }
        }
    }

    return GSrect();
}
