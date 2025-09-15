#ifndef AUDIO_SETTING_H_
#define AUDIO_SETTING_H_

class AudioSetting {
public:
    float
        MasterVolume{ 80.0f },
        SEVolume{ 100.0f },
        BGMVolume{ 100.0f };

public:
    AudioSetting();

    static AudioSetting Clear();
    void Cleared();
};

#endif
