#ifndef ANIMATION_EVENT_H_
#define ANIMATION_EVENT_H_

#include <gslib.h>
#include <functional>
#include<string>

// アニメーションイベント構造体
// アニメーションイベント (アニメーションの指定されたタイミングで処理を実行) に関する情報を保持する
struct AnimationEvent {
    // コンストラクタ
    AnimationEvent(GSuint motion, GSfloat time, std::function<void()> callback, std::string _name = "") :
        motion_{ motion },
        time_{ time },
        callback_{ callback },
        name_{ _name } {
    }

    // イベントを発生させるモーション番号
    GSuint motion_;
    // イベントを発生させるタイミング
    GSfloat time_;
    // イベント発生時のコールバック
    std::function<void()> callback_;

    std::string name_{ "" };
};

#endif // !ANIMATION_EVENT_H_
