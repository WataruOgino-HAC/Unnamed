#ifndef PLAY_SCENE_UI
#define PLAY_SCENE_UI

#include"UI/UI.h"

#include"UI/SoukouMinchoText.h"
#include"Assets.h"

class PlaySceneUI:public UI {
public:
    PlaySceneUI(GSuint _xID,GSuint _yID,GSuint _bID);

    void Update(float delta_time)override;
    void Draw()const override;

private:
    std::vector<UIParam>m_Param{ 3,UIParam() };

    enum BottanNum {
        B,Y,X,
    };

    SoukouMinchoText m_Text{ SoukouFont };

    const float M_SpriteSize{ 32.0f };
};

#endif
