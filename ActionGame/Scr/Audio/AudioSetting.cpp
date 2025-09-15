#include "AudioSetting.h"

AudioSetting::AudioSetting()
{
    Cleared();
}

AudioSetting AudioSetting::Clear()
{
    return AudioSetting();
}

void AudioSetting::Cleared()
{
    MasterVolume = 80.0f;
    SEVolume = 100.0f;
    BGMVolume = 100.0f;
}
