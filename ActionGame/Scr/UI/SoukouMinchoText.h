#ifndef SOUKOU_MINCHO_TEXT_H_
#define SOUKOU_MINCHO_TEXT_H_

#include"StringTexture.h"

class SoukouMinchoText :public StringTexture {
public:
    SoukouMinchoText(GSuint _ID);
    SoukouMinchoText(GSuint _ID, const GSvector2& _posi, const GScolor& _color = { 1.0f,1.0f,1.0f,1.0f }, const GSvector2& _scale = { 1.0f,1.0f }, const float& _rota = 0.0f);

private:
    virtual std::vector<std::string> GetBaseText()const;
};

#endif // !SOUKOU_MINCHO_TEXT_H_
