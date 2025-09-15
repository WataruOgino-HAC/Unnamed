#include "PlaySeceneUI.h"

#include"Config.h"

PlaySceneUI::PlaySceneUI(GSuint _xID, GSuint _yID, GSuint _bID)
{
    m_Param[X].ID = _xID;
    m_Param[Y].ID = _yID;
    m_Param[B].ID = _bID;

    for (auto& u : m_Param) {
        const auto texture{ gsGetTexture(u.ID) };
        u.Rect = GSrect{ 0,0,(float)texture->dwWidth,(float)texture->dwHeight };
        u.Transform.Scale = GSvector2::one() * (M_SpriteSize / (float)texture->dwHeight);
    }
}

void PlaySceneUI::Update(float delta_time)
{
}

void PlaySceneUI::Draw() const
{
    for (int i = 0; i < m_Param.size(); ++i) {
        // ButtonIcon
        const UIParam& p{ m_Param[i] };
        const UITransform& t{ p.Transform };

        GSvector2 pos;
        pos.x = M_SpriteSize / 2.0f;
        pos.y = Config::DefaultWindowSizeY - M_SpriteSize / 2.0f - (M_SpriteSize * (i + 1));

        DrawSprite2D(p.ID, &pos, &p.Rect, &p.Center, &p.Color, &t.Scale, t.Rotation);

        //  text
        std::string text{ "" };
        switch (i) {
        case X:text = "Attack"; break;
        case Y:text = "Skill"; break;
        case B:text = "Rolling"; break;
        }
        GSvector2 sca{ GSvector2::one() * 0.5f };
        pos.x += M_SpriteSize;
        pos.y = pos.y + (M_SpriteSize / 2.0f) - m_Text.GetCenter(text).y * 0.5f;

        m_Text.Draw2D(text, &pos, nullptr, &sca);
    }
}
