#include "AsyncSceneManager.h"
#include "IAsyncScene.h"
#include "AsyncLoadScene.h"

#include"GameManager.h"

// 内部リンケージ
namespace {
    // ヌルシーン
    // ファイル分けが面倒なので直書き
    class SceneNull : public IAsyncScene {
    public:
        void start() override {}
        void update(float delta_time) override {}
        void draw() const override {}
        bool is_end() const override { return false; }
        std::string next() const override { return "NullScene"; }
        void end() override {}
        void load() override {}
        void unload() override {}

    };

    // 唯一のインスタンス
    SceneNull null_scene;
}

// コンストラクタ
AsyncSceneManager::AsyncSceneManager() {
    init();

}

// デストラクタ
AsyncSceneManager::~AsyncSceneManager() {
    clear();

}

// シーンを更新する
void AsyncSceneManager::update(float delta_time) {
    // シーンが終了していたら次のシーンへ
    if (current_scene_->is_end()) {
        if (!current_scene_->end_update(delta_time))
            change(current_scene_->next());
    }
    else
    {
        current_scene_->update(delta_time);
    }

}

// シーンを描画する
void AsyncSceneManager::draw() const {
    current_scene_->draw();
}

// シーンを終了する
void AsyncSceneManager::end() {
    current_scene_->end();
    current_scene_ = &null_scene;
}

// シーンを追加する
void AsyncSceneManager::add(const std::string& name, IAsyncScene* scene) {
    scenes_[name].reset(scene);
}

// シーンを切り替える
void AsyncSceneManager::change(const std::string& name) {
    // ポインタだけ先に保持
    auto* prev_scene = current_scene_;
    // 前回のシーンを終了 (ここでヌルシーンになる)
    end();

    // プレイ中なら
    if (prev_scene != load_scene_.get()) {
        // 新しいシーンを取得
        auto* next_scene = scenes_[name].get();
        // 非同期ロード用シーンに渡す
        load_scene_->set_loading_scene(next_scene);
        // ロード用シーンを開始
        current_scene_ = load_scene_.get();
        current_scene_->start();
    }
    // ロードが終わった後なら
    else {
        // ロード済みシーンを開始
        current_scene_ = load_scene_->get_loaded_scene();
        current_scene_->start();
    }
}

// 初期化する
void AsyncSceneManager::clear() {
    // 念のため終了を呼び出す
    end();
    // ロード済みシーンのアンロード
    load_scene_->clear_current_scene();
    load_scene_.reset();
    // 配列の削除
    scenes_.clear(); // スマートポインタなのでこれでdeleteされる
    // メンバの初期化
    init();

}

IAsyncScene* AsyncSceneManager::CurrentScene() const
{
    if (current_scene_ == nullptr)return nullptr;
    return current_scene_;
}

// 初期化
void AsyncSceneManager::init() {
    // デフォルトの非同期ロード用のシーンを生成する
    load_scene_ = std::make_unique<AsyncLoadScene>();
    load_scene_->set_loading_scene(&null_scene);
    // シーン配列を初期化
    current_scene_ = &null_scene;
}
