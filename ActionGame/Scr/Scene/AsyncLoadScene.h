#ifndef ASYNC_LOAD_SCENE_H_
#define ASYNC_LOAD_SCENE_H_

#include "IAsyncScene.h"

#include"GSvector2.h"

// 非同期ロードシーン
// シーンマネージャー内部から使うことしか想定していない
class AsyncLoadScene : public IAsyncScene {
public:
    enum State {
        Start,
        Loading,
        Ready,
    };

    // コンストラクタ
    AsyncLoadScene();
    // デストラクタ
    ~AsyncLoadScene();
    // 開始する
    void start() override;
    // 更新する
    void update(float delta_time) override;
    // 描画する
    void draw() const override;
    // シーンが終了しているかを返す
    bool is_end() const override;
    // 次のシーン名を返す
    std::string next() const override;
    // 終了する
    void end() override;

    // アセットのロードをする
    void load() override {}
    // アセットのアンロードをする
    void unload() override {}

    // ロード対象のシーンをセット
    void set_loading_scene(IAsyncScene* load);
    // 実行中のシーンをアンロードする
    void clear_current_scene();
    // ロード済みシーンを取得
    IAsyncScene* get_loaded_scene() const;

    // 非同期処理を待つ
    void wait_async() const;

private:
    // 非同期ロード
    static void async_load(void* user);

    // ステート
    State state_;
    // ロード対象のシーン
    IAsyncScene* load_scene_;
    // アンロード対象のシーン
    IAsyncScene* unload_scene_;

    GSvector2 m_Center{ 0.0f,0.0f };
    float m_angle{ 0.0f };
};

#endif // !ASYNC_LOAD_SCENE_H_
