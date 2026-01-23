#include "Level.h"
#include "GameState.h"
#include "Cell.h"
#include "Pipe.h"
#include <queue>
#include <set>
#include <iostream>
constexpr auto LABEL_DURATION = 2000.0f;

Level::Level() : GameObject() {}// constructor

float timeFromLabel = 0;
bool playedWinSound = false;


//destructor
Level::~Level() {
	for (int r = 0; r < m_state->getRows(); ++r) {
		for (int c = 0; c < m_state->getCols(); ++c) {
			// delete each cell
			if (m_state->getGrid()[r][c]) {// if cell exists
				if (m_state->getGrid()[r][c]->isPipeCell()) {// if cell has a pipe
					delete m_state->getGrid()[r][c]->getPipe();// delete pipe
				}
				delete m_state->getGrid()[r][c];// delete cell
				m_state->getGrid()[r][c] = nullptr;// set pointer to nullptr
			}
		}
	}
	m_state->getGrid().clear();
	m_state->getPipes().clear(); // This clears the 2D vector of pointers
}


void Level::init() {
	//set rows and cols
	m_state->setRows(10);
	m_state->setCols(10);

	m_state->getGrid() = std::vector<std::vector<Cell*>>(m_state->getRows(), std::vector<Cell*>(m_state->getCols(), nullptr));// initialize grid
	m_state->getPipes() = std::vector<std::vector<Pipe*>>(m_state->getRows(), std::vector<Pipe*>(m_state->getCols(), nullptr));// initialize pipes grid	

	//Row 0
	m_state->getPipes()[0][8] = new CornerPipe(0, 8, 0);
	m_state->getPipes()[0][9] = new EndPipe(0, 9, 1);

	// Row 1
	m_state->getPipes()[1][3] = new CornerPipe(1, 3, 0);
	m_state->getPipes()[1][4] = new StraightPipe(1, 4, 0);
	m_state->getPipes()[1][5] = new StraightPipe(1, 5, 0);
	m_state->getPipes()[1][6] = new StraightPipe(1, 6, 0);
	m_state->getPipes()[1][7] = new CornerPipe(1, 7, 0);
	m_state->getPipes()[1][8] = new StraightPipe(1, 8, 1);

	// Row 2
	m_state->getPipes()[2][1] = new CornerPipe(2, 1, 0);
	m_state->getPipes()[2][2] = new StraightPipe(2, 2, 0);
	m_state->getPipes()[2][3] = new TJunctionPipe(2, 3, 0);
	m_state->getPipes()[2][4] = new StraightPipe(2, 4, 0);
	m_state->getPipes()[2][5] = new TJunctionPipe(2, 5, 0);
	m_state->getPipes()[2][6] = new StraightPipe(2, 6, 0);
	m_state->getPipes()[2][7] = new CrossPipe(2, 7, 0);
	m_state->getPipes()[2][8] = new CornerPipe(2, 8, 0);

	// Row 3
	m_state->getPipes()[3][1] = new StraightPipe(3, 1, 1);
	m_state->getPipes()[3][5] = new StraightPipe(3, 5, 1);
	m_state->getPipes()[3][7] = new StraightPipe(3, 7, 1);

	// Row 4
	m_state->getPipes()[4][1] = new TJunctionPipe(4, 1, 3);
	m_state->getPipes()[4][2] = new StraightPipe(4, 2, 0);
	m_state->getPipes()[4][3] = new StraightPipe(4, 3, 0);
	m_state->getPipes()[4][4] = new StraightPipe(4, 4, 0);
	m_state->getPipes()[4][5] = new CrossPipe(4, 5, 0);
	m_state->getPipes()[4][6] = new StraightPipe(4, 6, 0);
	m_state->getPipes()[4][7] = new CornerPipe(4, 7, 0);

	// Row 5
	m_state->getPipes()[5][1] = new StraightPipe(5, 1, 1);
	m_state->getPipes()[5][5] = new StraightPipe(5, 5, 1);

	// Row 6
	m_state->getPipes()[6][0] = new CornerPipe(6, 0, 0);
	m_state->getPipes()[6][1] = new CornerPipe(6, 1, 0);
	m_state->getPipes()[6][2] = new CornerPipe(6, 2, 0);
	m_state->getPipes()[6][3] = new StraightPipe(6, 3, 0);
	m_state->getPipes()[6][4] = new StraightPipe(6, 4, 0);
	m_state->getPipes()[6][5] = new CornerPipe(6, 5, 0);

	// Row 7
	m_state->getPipes()[7][0] = new StraightPipe(7, 0, 1);
	m_state->getPipes()[7][2] = new StraightPipe(7, 2, 1);

	// Row 8
	m_state->getPipes()[8][0] = new TJunctionPipe(8, 0, 4);
	m_state->getPipes()[8][1] = new StraightPipe(8, 1, 0);
	m_state->getPipes()[8][2] = new CornerPipe(8, 2, 0);

	// Row 9
	m_state->getPipes()[9][0] = new StartPipe(9, 0, 2);

	m_state->setNumPipes(39);// set total number of pipes

	m_state->setCellSize(2.0f);// set cell size

	for (int i = 0; i < m_state->getRows(); ++i) {
		for (int j = 0; j < m_state->getCols(); ++j) {
			m_state->getGrid()[i][j] = new Cell(i, j);// create cell
		}
	}

	// set start and end cells
	m_state->setStartCell(m_state->getGrid()[9][0]);
	m_state->setEndCell(m_state->getGrid()[0][9]);
}

void Level::update(float dt)
{
	if (m_state->getErrorMessage()) {
		if (timeFromLabel > LABEL_DURATION) {
			m_state->setErrorMessage(false);
			timeFromLabel = 0.0f;
		}
		else {
			timeFromLabel = timeFromLabel + dt;
		}
	}

	for (int i = 0; i < m_state->getRows(); ++i) {
		for (int j = 0; j < m_state->getCols(); ++j) {
			if (m_state->getGrid()[i][j])
				m_state->getGrid()[i][j]->update();// update each cell
		}
	}
}

void Level::draw()
{
	// set background
	m_brush_bkgnd.texture = "assets/background.png";
	m_brush_bkgnd.outline_opacity = 0.0f;
	m_brush_bkgnd.fill_opacity = 1.0f;
	graphics::setWindowBackground(m_brush_bkgnd);
	graphics::drawRect(m_state->getCanvasWidth() / 2, m_state->getCanvasHeight() / 2, 25, 20, m_brush_bkgnd);

	// draw cells
	for (int i = 0; i < m_state->getRows(); ++i) {
		for (int j = 0; j < m_state->getCols(); ++j) {
			if (m_state->getGrid()[i][j])
				m_state->getGrid()[i][j]->draw();// draw each cell
		}
	}

	// draw messages
	graphics::Brush br;
	graphics::setFont("assets/LuckiestGuy-Regular.ttf");
	br.outline_opacity = 1.0f;
	br.outline_width = 1.0f;
	if (m_state->getWaterRunning()) { //pipes connected
		br.fill_color[0] = 1.0f; br.fill_color[1] = (float)251 / 255; br.fill_color[2] = 0; //yellow
		graphics::drawText(5.4f, m_state->getCanvasHeight() / 2, 2.0f, "YOU  WIN!", br);
		if (!playedWinSound) {
			graphics::playSound("assets/win.wav", 0.4f, false);
			playedWinSound = true;
		}

	}
	if (m_state->getErrorMessage()) {//pipes not connected
		br.fill_color[0] = 1.0f; br.fill_color[1] = (float)64 / 255; br.fill_color[2] = 64 / 255;//red
		graphics::drawText(3.0f, m_state->getCanvasHeight() / 2, 2.0f, "FIX  THE  PIPES!", br);
		graphics::playSound("assets/lose.wav", 0.1f, false);
		playedWinSound = false;
	}
}


//getter
Cell* Level::getCell(int row, int col) {
	if (row < 0 || row >= m_state->getRows() || col < 0 || col >= m_state->getCols())
		return nullptr;
	return m_state->getGrid()[row][col];
}


bool Level::allPipesConnected() {// check if all pipes are connected
	for (int i = 0; i < m_state->getRows(); ++i) {// iterate through each cell
		for (int j = 0; j < m_state->getCols(); ++j) {
			if (m_state->getGrid()[i][j]->isPipeCell()) {// if cell has a pipe
				Pipe* pipe = m_state->getGrid()[i][j]->getPipe();// get pipe
				if (pipe->getType() == PipeType::STRAIGHT || pipe->getType() == PipeType::CORNER) {
					if (m_state->getGrid()[i][j]->getNeighbors().size() != 2) {
						return false;
					}
				}
				if (pipe->getType() == PipeType::T_JUNCTION) {
					if (m_state->getGrid()[i][j]->getNeighbors().size() != 3) {
						return false;
					}
				}
				if (pipe->getType() == PipeType::CROSS) {
					if (m_state->getGrid()[i][j]->getNeighbors().size() != 4) {
						return false;
					}
				}
				if (pipe->getType() == PipeType::START_PIPE || pipe->getType() == PipeType::END_PIPE) {
					if (m_state->getGrid()[i][j]->getNeighbors().size() != 1) {
						return false;
					}
				}
			}
		}
	}
	return true;
}

void Level::flowWater() {// flow water through the pipes
	if (!m_state->getStartCell()) return;

	std::queue<Cell*> q;// queue for BFS
	std::set<Cell*> visited;// set for visited cells

	q.push(m_state->getStartCell());// start from the start cell
	visited.insert(m_state->getStartCell());// mark start cell as visited

	bool reachedEnd = false;// flag to check if end cell is reached

	while (!q.empty()) {// while queue is not empty
		Cell* c = q.front();// get front cell
		q.pop();// remove front cell
		// Check if current cell is the target
		if (c == m_state->getEndCell()) {
			if (allPipesConnected()) {
				reachedEnd = true;
				break;
			}
		}
		for (Cell* n : c->getNeighbors()) {// get neighbors
			if (n && visited.find(n) == visited.end()) {// if neighbor is not visited
				visited.insert(n);// mark neighbor as visited
				q.push(n);// add neighbor to queue
			}
		}
	}

	if (reachedEnd) {// if end cell is reached
		m_state->setWaterRunning(true);// set water running to true
		graphics::playSound("assets/water.wav", 0.15f, false);
	}
	else {
		m_state->setWaterRunning(false);// set water running to false
		m_state->setErrorMessage(true);// print "FIX THE PIPES!" message
	}
}