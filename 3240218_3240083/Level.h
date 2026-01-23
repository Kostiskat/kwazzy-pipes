#pragma once
#include "sgg/graphics.h"
#include "GameObject.h"
#include "Cell.h"
#include <vector>

// Forward declarations
class GameState;
class Pipe;

class Level : public GameObject {
	graphics::Brush m_brush_bkgnd;// brush for background
public:
	Level(); // constructor
	~Level();// destructor

	// getters
	Cell* getCell(int row, int col);// get cell at (row, col)

	void update(float dt);
	void draw();
	void init();

	bool allPipesConnected(); // check if all pipes are connected
	void flowWater();// flow water through the pipes 
};