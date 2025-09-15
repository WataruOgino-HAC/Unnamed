#ifndef GAME_DATA_H_
#define GAME_DATA_H_

class GameData {
public:
    GameData() = default;

    void Reset();

    bool playerDead{ false };

    float time{ 0.0f };

    int killCount{ 0 };
};

#endif
