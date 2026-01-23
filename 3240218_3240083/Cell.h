#pragma once
#include "Pipe.h"
#include "GameObject.h"
#include "sgg/graphics.h"

class GameState;// forward declaration

class Cell :public GameObject {
protected:
	int row, col; // grid position
	float x, y; // cell center position
	Pipe* pipe = nullptr;  // PipeNode in this cell

	graphics::Brush br; // brush for drawing

	bool hovered = false; // hover state
public:
	Cell(int row, int col); // constructor
	~Cell(); // destructor

	//getters
	int getRow();
	int getCol();
	Pipe* getPipe();

	void draw();
	void update();
	bool isPipeCell();// check if cell has a pipe
	bool contains(float m_x, float m_y);// check if point is inside cell
	void rotatePipe();// rotate the pipe in the cell
	std::vector<Cell*> getNeighbors();// get neighboring cells connected by pipes
};