#ifndef _KEYSET_H
#define _KEYSET_H

#include "controller.h"

#include <SDL.h>

#include <vector>
#include <iostream>

using namespace std;

struct KeySet{
	SDL_Scancode left = SDL_SCANCODE_UNKNOWN,
                 right = SDL_SCANCODE_UNKNOWN,
                 forward = SDL_SCANCODE_UNKNOWN, 
                 back = SDL_SCANCODE_UNKNOWN,
                 shoot = SDL_SCANCODE_UNKNOWN;
	
	void serialize(ostream& output) const;
	static KeySet deserialize(istream& input);
    
    bool undefined() const;
};

class KeyController : public Controller{
	KeyState state;
	KeySet key_set;
public:
	KeyController(const KeySet& key_set);
	
	void handle_event(const SDL_Event& event);
	KeyState get_state();
};

class KeySetManager{
	vector<KeySet> keysets;
	vector<int> ids;
	
	
	int next_id;
	
	const string filename;
	
	void load();
	void save() const;
	
	int get_index(int id) const;
public:
	KeySetManager(const string& filename);
	
	const KeySet& get_keys(int id) const;
	void set_keys(int id, const KeySet& keys);
	
	int get_new();
	void remove(int id);
};

#endif
