#include "SoukouMinchoText.h"

using namespace std;

SoukouMinchoText::SoukouMinchoText(GSuint _ID)
{
    m_Param.ID = _ID;

    m_width = 28;
    m_Height = 32;
}

SoukouMinchoText::SoukouMinchoText(GSuint _ID, const GSvector2& _posi, const GScolor& _color, const GSvector2& _scale, const float& _rota)
{
    m_Param.ID = _ID;
    m_Transform.Position = _posi;
    m_Param.Color = _color;
    m_Transform.Scale = _scale;
    m_Transform.Rotation = _rota;

    m_width = 28;
    m_Height = 32;
}

vector<string> SoukouMinchoText::GetBaseText() const
{
    const static vector<string> text{
        "abcdefghij",
        "klmnopqrst",
        "uvwxyz    ",
        "ABCDEFGHIJ",
        "KLMNOPQRST",
        "UVWXYZ    ",
        "0123456789",
        "!?+-/%.:' "
    };

    return text;
}
