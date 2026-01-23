#include "GameObject.h"
#include "GameState.h"

GameState* GameObject::m_state = nullptr;// initialize static member
GameObject::GameObject() {
	m_state = GameState::getInstance();
}
