#ifndef ASYNC_SCENE_MANAGER_H_
#define ASYNC_SCENE_MANAGER_H_

#include <unordered_map>
#include <memory>
#include <string>

class IAsyncScene;
class AsyncLoadScene;

// 非同期ロード対応シーンマネージャー
class AsyncSceneManager {
public:
    // コンストラクタ
    AsyncSceneManager();
    // デストラクタ
    ~AsyncSceneManager();
    // シーンを更新する
    void update(float delta_time);
    // シーンを描画する
    void draw() const;

    // シーンを終了する
    void end();

    // シーンを追加する
    void add(const std::string& name, IAsyncScene* scene);
    // シーンを切り替える
    void change(const std::string& name);
    // 初期化する
    void clear();

    IAsyncScene* CurrentScene()const;

private:
    // コピー禁止
    AsyncSceneManager(const AsyncSceneManager& other) = delete;
    // コピー禁止
    AsyncSceneManager& operator = (const AsyncSceneManager& other) = delete;

    // 初期化
    void init();

private:
    // シーンの辞書配列
    std::unordered_map <std::string, std::unique_ptr<IAsyncScene>> scenes_;
    // 現在のシーン
    IAsyncScene* current_scene_;
    // 非同期ロード用のシーン
    std::unique_ptr<AsyncLoadScene> load_scene_;

};

#endif // !ASYNC_SCENE_MANAGER_H_
