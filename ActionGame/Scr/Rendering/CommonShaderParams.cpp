#include "CommonShaderParams.h"
#include <gslib.h>

GSmatrix4 CommonShaderParams::ViewMatrix() {
    GSmatrix4 v;
    gsMatrix4GetModelViewProjectionFromOpenGL(nullptr, &v, nullptr, nullptr);
    return v;
}

GSmatrix4 CommonShaderParams::ProjectionMatrix() {
    GSmatrix4 p;
    glGetFloatv(GL_PROJECTION_MATRIX, p);
    return p;
    // gsMatrix4GetModelViewProjectionFromOpenGL()の中身を見たところ
    // 大半がビュー行列の取得処理だったため、
    // プロジェクション行列のところだけ分離したほうが
    // 無駄な処理が減ると判断した。
}

// Unityのシェーダーパラメータ
// https://docs.unity3d.com/ja/current/Manual/SL-UnityShaderVariables.html

GSvector4 CommonShaderParams::ProjectionParams() {
    // 遠近クリップ面の情報
    float near, far;
    gsGetClippingPlane(&near, &far); // near, far

    GSvector4 projectionParams;
    projectionParams.x = -1.0f; // OpenGLだと-1らしいが、今回はあまり関係ない
    projectionParams.y = near;
    projectionParams.z = far;
    projectionParams.w = 1.0f / projectionParams.z; // 1 / far

    return projectionParams;
}

GSvector4 CommonShaderParams::ScreenParams() {
    GLint viewport[4];
    // ビューポートの取得
    glGetIntegerv(GL_VIEWPORT, viewport);

    GSvector4 screenParams;
    screenParams.x = viewport[2]; // width
    screenParams.y = viewport[3]; // height
    screenParams.z = 1.0f + (1.0f / screenParams.x);
    screenParams.w = 1.0f + (1.0f / screenParams.y);

    return screenParams;
}

GSvector4 CommonShaderParams::ZBufferParams() {
    // 遠近クリップ面の情報
    float near, far;
    gsGetClippingPlane(&near, &far); // near, far

    GSvector4 zBufferParams;
    zBufferParams.y = (far / near); // far / near
    zBufferParams.x = 1.0f - zBufferParams.y; // 1 - far / near
    zBufferParams.z = zBufferParams.x / far;
    zBufferParams.w = zBufferParams.y / far;

    return zBufferParams;
}
