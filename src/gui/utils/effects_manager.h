#ifndef _EFFECTS_MANAGER_H
#define _EFFECTS_MANAGER_H

#include "SDL.h"

#include <set>
#include <memory>

using namespace std;

class Effect{
public:
    virtual bool step() = 0;
    virtual void draw(SDL_Renderer* renderer) = 0;
};  

class EffectsManager{
    set<unique_ptr<Effect>> effects;
public:
    void clear();
    void add_effect(unique_ptr<Effect>&& effect);
    
    void step();
    void draw(SDL_Renderer* renderer);
};

#endif
