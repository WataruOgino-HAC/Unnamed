#ifndef SCORE_H_
#define SCORE_H_

#include"UI/UI.h"
#include"UI/SoukouMinchoText.h"
#include"Assets.h"

class Score :public UI {
public:
    Score(const GSvector2& _pos);
    ~Score();

    virtual void Update(float delta_time)override;
    virtual void Draw()const override;

    virtual void SetParam(const std::string& _message, const void* _param)override;
    virtual const void* GetParam()const override;

    float GetTime()const;

private:
    float m_Score{ 0.0f };
    float m_ScoreTrue{ 0.0f };
    float m_ScoreVelocity{ 0.0f };
    const float m_ScoreAddTime{ 2.0f };

    SoukouMinchoText m_Soukou{ SoukouFont };
};

#endif // !SCORE_H_
