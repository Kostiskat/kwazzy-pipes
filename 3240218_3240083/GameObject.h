#pragma once
#include "GameState.h"

class GameState;// forward declaration

class GameObject {
protected:
	static GameState* m_state; // pointer to game state
public:
	GameObject(); // constructor
	virtual ~GameObject() {} // destructor

	virtual void update(float dt) {}
	virtual void draw() {}
	virtual void init() {}
};
