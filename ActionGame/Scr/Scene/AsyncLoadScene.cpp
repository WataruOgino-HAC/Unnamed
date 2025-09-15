#include "AsyncLoadScene.h"

#include <GSgame.h>
#include<format>

#include"UI/SoukouMinchoText.h"
#include"Assets.h"

const SoukouMinchoText SOUKOU{ SoukouFont };

// コンストラクタ
AsyncLoadScene::AsyncLoadScene() :
    state_{ Ready },
    load_scene_{ this },
    unload_scene_{ this } {
}

// デストラクタ
AsyncLoadScene::~AsyncLoadScene() {
    clear_current_scene();
}

// 開始する
void AsyncLoadScene::start() {
    wait_async();
    // 非同期ロード
    state_ = Start;
    totalCount = 0;
    nowLoadCount = 0;
    gslib::Window::instance().run_thread(async_load, this);

    const auto tex_{ gsGetTexture(LoadCircleTexture) };
    m_Center = { float(tex_->dwWidth) / 2.0f,float(tex_->dwHeight) / 2.0f };
}

// 更新する
void AsyncLoadScene::update(float delta_time) {
    m_angle += 2.0f * delta_time;
}

// 描画する
void AsyncLoadScene::draw() const {
    SOUKOU.DrawSprite2D(IronWall, nullptr, nullptr, nullptr, nullptr, nullptr, 0);

    GSvector2 win_{ 1280.0f,720.0f };

    float p_{ (totalCount > 0.0f ? (nowLoadCount / totalCount) : 0.0f) * 100.0f };
    std::string text_{ std::format("Now Loading {:06.2f}%",p_) };

    //std::string text_{ "Now Loading" + +"..." };
    GSvector2 pos_{ win_.x / 2.0f - SOUKOU.GetCenter(text_).x,win_.y / 2.0f + 192.0f };
    SOUKOU.Draw2D(text_, &pos_);

    pos_ = { win_ / 2.0f };
    SOUKOU.DrawSprite2D(LoadCircleTexture, &pos_, nullptr, &m_Center, nullptr, nullptr, m_angle);
}

// シーンが終了しているかを返す
bool AsyncLoadScene::is_end() const {
    return state_ == Ready;
}

// 次のシーン名を返す
std::string AsyncLoadScene::next() const {
    return "AsyncLoadScene";
}

// 終了する
void AsyncLoadScene::end() {
    // 実行中の非同期ロードの終了を待つ (ロード中に終了したときに備えて待つ)
    wait_async();
}

// ロード対象のシーンをセット
void AsyncLoadScene::set_loading_scene(IAsyncScene* load) {
    // 非同期ロード実行中にメンバが書き換わると、ロード・アンロードの対象が変わってしまう可能性があるので
    // 非同期ロードの終了までスレッドを停止する
    wait_async();
    unload_scene_ = load_scene_; // アンロード対象
    load_scene_ = load; // ロード対象
}

// 実行中のシーンをアンロードする
void AsyncLoadScene::clear_current_scene() {
    wait_async();
    load_scene_->unload();
    load_scene_->DeleteList();
    // 初期化
    load_scene_ = this;
    unload_scene_ = this;
}

// ロード済みシーンを取得
IAsyncScene* AsyncLoadScene::get_loaded_scene() const {
    return load_scene_;
}

// 非同期処理を待つ
void AsyncLoadScene::wait_async() const {
    // 実行中の非同期ロードがあれば終了する
    if (!is_end()) {
        gslib::Window::instance().join_thread(); // 終了待ち
    }
}

// 非同期ロード
void AsyncLoadScene::async_load(void* user) {
    auto* async = (AsyncLoadScene*)user;
    if (async->state_ == Start) {
        // なぜか開始時にこの関数だけ2回呼ばれたり呼ばれなかったりしたので、if分岐で処理
        async->state_ = Loading;
        async->unload_scene_->unload();
        async->unload_scene_->DeleteList();
        async->load_scene_->load();
        async->load_scene_->LoadList();
        async->state_ = Ready; // ロード終了
    }
}
