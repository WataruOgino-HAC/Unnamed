#include "Tween.h"
#include "ValueUnit.h"
#include"Vector2Unit.h"
#include "Vector3Unit.h"

std::list<std::unique_ptr<TweenUnit>> Tween::units_;

void Tween::Add(TweenUnit* unit) {
    units_.push_back(std::unique_ptr<TweenUnit>{unit});
}

void Tween::Update(float delta_time) {
    // 全てのTweenUnitの更新処理を呼び出す
    for (auto& unit : units_) {
        unit->Update(delta_time);
    }

    // 終了したTweenUnitは削除する
    for (auto itr = units_.begin(); itr != units_.end(); ) {
        if ((*itr)->IsFinished()) {
            // 中身のTweenUnitをdeleteしてから
            itr->reset();
            // リストの要素を削除する
            itr = units_.erase(itr);
        }
        else {
            ++itr;
        }
    }
}

void Tween::Clear() {
    units_.clear();
}

TweenUnit& Tween::Value(float from, float to,
    float duration, std::function<void(float)>
    update_func)
{
    TweenUnit* unit = new ValueUnit(from, to, duration, update_func);
    Add(unit); // リストに加えて管理対象とする
    return *unit; // TweenUnitの参照を返却する
}

TweenUnit& Tween::Vector2(const GSvector2& from, const GSvector2& to,
    float duration, std::function<void(const GSvector2&)> update_func)
{
    TweenUnit* unit = new Vector2Unit(from, to, duration, update_func);
    Add(unit);
    return *unit;
}

TweenUnit& Tween::Vector3(const GSvector3& from, const GSvector3& to,
    float duration, std::function<void(const GSvector3&)> update_func)
{
    TweenUnit* unit = new Vector3Unit(from, to, duration, update_func);
    Add(unit);
    return *unit;
}

TweenUnit& Tween::DelayCall(float delay_time, std::function<void()> callback)
{
    TweenUnit* unit = new TweenUnit(delay_time);
    unit->OnComplete(callback);
    Add(unit);
    return *unit;
}

void Tween::Cancel(const std::string& name)
{
    // 全ての項目を走査して、名前が一致したものを削除する
    for (auto itr = units_.begin(); itr != units_.end(); ) {
        if ((*itr)->Name() == name) {
            itr->reset();
            itr = units_.erase(itr);
        }
        else {
            ++itr;
        }
    }
}

void Tween::Cancel(const TweenUnit* _unit)
{
    for (auto i = units_.begin(); i != units_.end();) {
        if (_unit == i->get()) {
            i = units_.erase(i);
        }
        else {
            ++i;
        }
    }
}

void Tween::Complete()
{
    for (auto& t : units_) {
        t->Update(10.0f);
    }
}
