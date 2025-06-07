#include "effects_manager.h"

void EffectsManager::clear(){
    effects.clear();
}
void EffectsManager::add_effect(unique_ptr<Effect>&& effect){
    effects.insert(move(effect));
}

void EffectsManager::step(){
    set<const unique_ptr<Effect>*> removed;
    for(const auto& effect: effects){
        if(effect->step()) removed.insert(&effect);
    }
    
    for(const auto& effect: removed){
        effects.erase(*effect);
    }
}
void EffectsManager::draw(SDL_Renderer* renderer){
    for(const auto& effect: effects){
        effect->draw(renderer);
    }
}
