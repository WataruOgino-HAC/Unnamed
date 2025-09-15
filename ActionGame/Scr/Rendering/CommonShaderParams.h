#ifndef COMMON_SHADER_PARAMS_H_
#define COMMON_SHADER_PARAMS_H_

#include <GStype.h>

// シェーダーパラメータを取得するための静的クラス
class CommonShaderParams {
public:

    // ビュー行列
    static GSmatrix4 ViewMatrix();
    // プロジェクション行列
    static GSmatrix4 ProjectionMatrix();

    // プロジェクション情報
    static GSvector4 ProjectionParams();
    // スクリーン情報
    static GSvector4 ScreenParams();
    // 深度バッファ情報
    static GSvector4 ZBufferParams();

private:
    CommonShaderParams() = delete;

};

#endif // !COMMON_SHADER_PARAMS_H_
