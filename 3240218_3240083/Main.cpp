//Θεοδώρα Φρουζάκη 3240218 p3240218@aueb.gr
//Κωσταντίνος Κατάκαλος 3240083 p3240083@aueb.gr

//fonts from https://fonts.google.com/
//graphics from https://itch.io/game-assets
//background from https://opengameart.org/content/industrial-background-2d
//SFX from https://pixabay.com/sound-effects/ , https://mixkit.co/free-sound-effects/game 

#include <sgg/graphics.h>
#include <sgg/scancodes.h>
#include "GameState.h"
#include "GameObject.h"
#include "Level.h"
#include "Cell.h"
#include "Pipe.h"

void init() {
	GameState::getInstance()->init();
}

void draw() {
	GameState::getInstance()->draw();
}

void update(float dt) {
	GameState::getInstance()->update(dt);
}


int main() {
	graphics::createWindow(800, 600, "Kwazy Pipes");// create window

	graphics::setCanvasSize(GameState::getInstance()->getCanvasWidth(), GameState::getInstance()->getCanvasHeight());// set canvas size

	graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);// set canvas scale mode

	init();// initialize game state

	graphics::setDrawFunction(draw);// set draw function
	graphics::setUpdateFunction(update);// set update function
	graphics::startMessageLoop();

	return 0;
}