#ifndef TWEEN_UNIT_H_
#define TWEEN_UNIT_H_

#include <string>
#include <functional>
#include <gslib.h>
#include <GSeasing.h>

// イージング種別
enum class EaseType {
    Linear,
    EaseInBack,
    EaseInCirc,
    EaseInCubic,
    EaseInExpo,
    EaseInQuad,
    EaseInQuart,
    EaseInQuint,
    EaseInSine,
    EaseOutBack,
    EaseOutBounce,
    EaseOutCirc,
    EaseOutCubic,
    EaseOutElastic,
    EaseOutExpo,
    EaseOutQuad,
    EaseOutQuart,
    EaseOutQuint,
    EaseOutSine,
    EaseInOutBack,
    EaseInOutCirc,
    EaseInOutCubic,
    EaseInOutExpo,
    EaseInOutQuad,
    EaseInOutQuart,
    EaseInOutQuint,
    EaseInOutSine,
    Punch,
};

class TweenUnit {
public:
    TweenUnit(float duration);
    virtual ~TweenUnit() = default;

    void Update(float delta_time);

    bool IsFinished() const;

    /// <summary>
    /// Set of ease
    /// </summary>
    /// <param name="ease_type">ease type</param>
    /// <returns></returns>
    TweenUnit& Ease(EaseType ease_type);

    /// <summary>
    /// spring move
    /// </summary>
    /// <param name="overshoot"spring power></param>
    /// <returns></returns>
    TweenUnit& Overshoot(float overshoot);

    /// <summary>
    /// Set delay
    /// </summary>
    /// <param name="delay">delay time</param>
    /// <returns></returns>
    TweenUnit& Delay(float delay);

    /// <summary>
    /// call back
    /// </summary>
    /// <param name="complete_func"></param>
    /// <returns></returns>
    TweenUnit& OnComplete(std::function<void()> complete_func);

    /// <summary>
    /// get name
    /// </summary>
    /// <returns>name</returns>
    const std::string& Name() const;

    /// <summary>
    /// set name
    /// </summary>
    /// <param name="name"></param>
    /// <returns></returns>
    TweenUnit& Name(const std::string& name);

    // コピー禁止
    TweenUnit(const TweenUnit& other) = delete;
    TweenUnit& operator = (const TweenUnit& other) = delete;

protected:
    // 派生クラスごとの更新処理
    virtual void OnUpdate(float progress) {}

private:
    float duration_{ 0.0f };
    float elapsed_{ 0.0f };
    bool is_finished_{ false };
    EaseType ease_type_{ EaseType::Linear };
    float overshoot_{ 1.70158f };
    float delay_{ 0.0f };
    std::function<void()> complete_func_{};
    std::string name_{};
    // 値にイージングを適用する
    static float apply_ease(float value, EaseType ease_type, float overshoot);
};

#endif
