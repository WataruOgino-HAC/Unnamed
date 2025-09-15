#ifndef UI_MANAGER_H_
#define UI_MANAGER_H_

#include<list>
#include<vector>
#include<string>
#include<memory>

class UI;

class UIManager {
public:
    UIManager() = default;
    ~UIManager();

    void Add(UI* _ui);

    void Start();
    void Update(float delta_time);
    void Draw()const;

    void Remove();

    UI* Find(const std::string& name)const;

    void Clear();

    UIManager(const UIManager& oher) = delete;
    UIManager& operator=(const UIManager& ohter) = delete;

private:
    std::list<std::unique_ptr<UI>> m_UI;

};

#endif
