#include "sounds.h"

#include <map>
#include <utility>

#include <iostream>

const int SOUND_CHANNELS = 4;

static map<pair<string, double>, unique_ptr<Sound>>& get_sounds(){
    static map<pair<string, double>, unique_ptr<Sound>> sounds;
    return sounds;
}

static const string BASE_PATH = "data/sounds/";

void free_sounds(){
    for(auto& [key, sound]: get_sounds()){
        sound = nullptr;
    }
}

bool load_sounds(){
    atexit(free_sounds);

    for(auto& [key, sound]: get_sounds()){
        auto& [name, volume] = key;
        sound = make_unique<Sound>(BASE_PATH + name + ".wav", volume);
        if(!sound->is_loaded()) return false;
    }
    return true;
}

const unique_ptr<Sound>& register_sound(string&& name, double volume){
    auto key = make_pair(move(name), volume);
    if(get_sounds().count(key) == 0) get_sounds().insert({key, nullptr});
    return get_sounds()[key];
}

Sound::Sound(const string& path, double volume) : sound(Mix_LoadWAV(path.c_str())){
    if(is_loaded()) Mix_VolumeChunk(sound, MIX_MAX_VOLUME * volume);
}

Sound::~Sound(){
    if(is_loaded()) Mix_FreeChunk(sound);
    sound = NULL;
}

bool Sound::is_loaded() const{
    return sound != NULL;
}

void Sound::play() const{
    Mix_PlayChannel(-1, sound, 0);
}

void Sound::silence_all(){
    Mix_HaltChannel(-1);
}
