#ifndef TWEEN_H_
#define TWEEN_H_
#include <list>
#include<memory>
#include "TweenUnit.h"

// Tweenモーションを管理するstaticクラス。
// 1つ1つの動きはTweenUnitクラスが行う。
// このクラスでは、複数のTweenモーションの管理を行う。

class Tween {
public:
    // TweenUnitを追加して管理下に置く
    static void Add(TweenUnit* unit);

    // 管理下のTweenUnitの更新処理を呼び出す
    static void Update(float delta_time);

    // 管理下のTweenUnitを全て削除する
    static void Clear();

    /// <summary>
    /// tween float
    /// </summary>
    /// <param name="from">from</param>
    /// <param name="to">to</param>
    /// <param name="duration">duration(f)</param>
    /// <param name="update_func">update function</param>
    /// <returns></returns>
    static TweenUnit& Value(float from, float to,
        float duration, std::function<void(float)> update_func);

    /// <summary>
    /// tween vector2
    /// </summary>
    /// <param name="from">from</param>
    /// <param name="to">to</param>
    /// <param name="duration">duration</param>
    /// <param name="update_func">update function</param>
    /// <returns></returns>
    static TweenUnit& Vector2(const GSvector2& from, const GSvector2& to,
        float duration, std::function<void(const GSvector2&)>update_func);

    /// <summary>
    /// tween vector3
    /// </summary>
    /// <param name="from">from</param>
    /// <param name="to">to</param>
    /// <param name="duration">duration (f)</param>
    /// <param name="update_func">update function</param>
    /// <returns></returns>
    static TweenUnit& Vector3(const GSvector3& from, const GSvector3& to,
        float duration, std::function<void(const GSvector3&)> update_func);

    /// <summary>
    /// delay
    /// </summary>
    /// <param name="delay_time">delay time</param>
    /// <param name="callback">call function</param>
    /// <returns></returns>
    static TweenUnit& DelayCall(float delay_time, std::function<void()> callback);

    /// <summary>
    /// cancel
    /// </summary>
    /// <param name="name">name</param>
    static void Cancel(const std::string& name);

    /// <summary>
    /// cancel
    /// </summary>
    /// <param name="_unit">unit address</param>
    static void Cancel(const TweenUnit* _unit);

    /// <summary>
    /// all complete
    /// </summary>
    static void Complete();

private:
    // インスタンス生成禁止
    Tween() = delete;
    // 複数のTweenUnitを管理するためのリスト
    static std::list<std::unique_ptr<TweenUnit>> units_;
};

#endif
