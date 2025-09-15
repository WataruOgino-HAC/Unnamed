#ifndef I_ASYNC_SCENE_H_
#define I_ASYNC_SCENE_H_

#include <string>
#include<list>
#include<gslib.h>
#include<functional>

// 非同期ロード対応シーンインターフェース
class IAsyncScene {
public:
    // 仮想デストラクタ
    virtual ~IAsyncScene() = default;
    // 開始する
    virtual void start() = 0;
    // 更新する
    virtual void update(float delta_time) = 0;
    /// <summary>
    /// 終了用 更新処理
    /// </summary>
    /// <param name="delta_time"></param>
    /// <returns>false -> 処理終了</returns>
    virtual bool end_update(float delta_time);
    // 描画する
    virtual void draw() const = 0;

    // シーンが終了しているかを返す
    virtual bool is_end() const;
    // 次のシーン名を返す
    virtual std::string next() const;
    // 終了する
    virtual void end() = 0;

    virtual void SceneEnd();

    //--- 非同期処理用関数 --- //

    // アセットのロードをする
    virtual void load() = 0;
    // アセットのアンロードをする
    virtual void unload() = 0;

    void LoadList();
    void DeleteList();

protected:

    void SetLoadEx(std::function<GSboolean()> _function);
    void SetLoad(std::function<void()> _function);

    void SetDelete(std::function<void()> _function);

    void LoadMesh(GSuint _id, const std::string& _path);
    void LoadSkinMesh(GSuint _id, const std::string& _path);
    void LoadShader(GSuint _id, const std::string& _path);
    void LoadShader(GSuint _id, const std::string& _pathVert, const std::string& _pathFlag);
    void LoadOctree(GSuint _id, const std::string& _path);
    void LoadTexture(GSuint _id, const std::string& _path);
    void LoadEffect(GSuint _id, const std::string& _path);
    void LoadSE(GSuint _id, const std::string& _path, int cnt = 16, GWAVEFLAG _flag = GWAVE_DEFAULT);
    void LoadBGM(GSuint _id, const std::string& _path, bool _loop = true);

    void ExLoadMesh(GSuint _id, const std::string& _path);
    void ExLoadSkinMesh(GSuint _id, const std::string& _path);
    void ExLoadShader(GSuint _id, const std::string& _path);
    void ExLoadShader(GSuint _id, const std::string& _pathVert, const std::string& _pathFlag);
    void ExLoadOctree(GSuint _id, const std::string& _path);
    void ExLoadTexture(GSuint _id, const std::string& _path);
    void ExLoadEffect(GSuint _id, const std::string& _path);
    void ExLoadSE(GSuint _id, const std::string& _path, int cnt = 16, GWAVEFLAG _flag = GWAVE_DEFAULT);
    void ExLoadBGM(GSuint _id, const std::string& _path, bool _loop = true);

protected:
    bool m_IsEnd{ false };

    static std::list<std::function<GSboolean()>> m_LoadList;
    static std::list<std::function<void()>> m_DeleteList;

public:
    //必要なロードー数
    static float totalCount;
    //ロードの進捗率
    static float nowLoadCount;

    std::string name{ "" };
};

#endif // !I_ASYNC_SCENE_H_
