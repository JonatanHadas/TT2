#ifndef _SOUNDS_H
#define _SOUNDS_H

#include "SDL_mixer.h"

#include <memory>

using namespace std;

extern const int SOUND_CHANNELS;

bool load_sounds();

class Sound{
    Mix_Chunk* sound;
public:
    Sound(const string& path, double volume);
    ~Sound();

    Sound(const Sound&) = delete;
    Sound(Sound&&) = delete;
    
    Sound& operator=(const Sound&) = delete;
    Sound& operator=(Sound&&) = delete;
    
    bool is_loaded() const;
    
    void play() const;
    
    static void silence_all();
};

const unique_ptr<Sound>& register_sound(string&& name, double volume);

#endif
