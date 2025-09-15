#include "Fog.h"

#include<GSgame.h>
#include<imgui/imgui.h>
#include<Tween/Tween.h>

#include"Assets.h"

void Fog::Load(GSuint _id)
{
    gsLoadShader(_id, "Assets/Shader/RenderTexture.vert", "Assets/Shader/Fog.frag");
    ID = _id;
}

void Fog::Start()
{
    const auto
        w{ gslib::Window::instance().get_width() },
        h{ gslib::Window::instance().get_height() };

    gsCreateRenderTarget(RtBaseScene, w, h, GS_TRUE, GS_TRUE, GS_TRUE);
}

void Fog::Update(float delta_time)
{
#ifdef _DEBUG
    ImGui::Begin("Fog"); {
        ImGui::ColorEdit4("color", m_Color);
        ImGui::DragFloat("start", &m_Start);
        ImGui::DragFloat("end", &m_End);
    }ImGui::End();
#endif // !

}

void Fog::Draw() const
{
    gsBeginShader(ID); {
        // 元画像テクスチャの設定
        gsSetShaderParamTexture("u_RenderTexture", 0);
        gsBindRenderTargetTextureEx(RtBaseScene, 0, 0);
        // デプスバッファテクスチャの設定
        gsSetShaderParamTexture("u_DepthTexture", 1);
        gsBindRenderTargetDepthEx(RtBaseScene, 1);
        // zバッファパラメータの設定
        GSvector4 zparams = zbuffer_params(m_Near, m_Far);
        gsSetShaderParam4f("u_ZBufferParams", &zparams);
        // フォグのカラーの設定
        gsSetShaderParam4f("u_FogColor", &m_Color);
        // フォグの開始位置の設定
        gsSetShaderParam1f("u_FogStart", m_Start);
        // フォグの終了位置の設定
        gsSetShaderParam1f("u_FogEnd", m_End);
        // レンダーターゲットを描画
        gsDrawRenderTargetEx(RtBaseScene);
        // テクスチャのバインド解除
        gsUnbindRenderTargetTextureEx(RtBaseScene, 0, 0);
        gsUnbindRenderTargetDepthEx(RtBaseScene, 1);
        // シェーダーを無効にする
    }gsEndShader();
}

GSvector4 Fog::zbuffer_params(float near, float far) const
{
    float x = 1.0f - (far / near);
    float y = (far / near);
    float z = x / far;
    float w = y / far;
    return GSvector4{ x, y, z, w };
}
