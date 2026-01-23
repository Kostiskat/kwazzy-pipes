#include "GameState.h"
#include "Level.h"

GameState* GameState::m_instance = nullptr;// initialize static member
GameState::GameState() {}// private constructor

GameState::~GameState() {// destructor
	if (m_current_level)
		delete m_current_level;
}

//getters
GameState* GameState::getInstance() {
	if (m_instance == nullptr) {
		m_instance = new GameState();
	}
	return m_instance;
}

float GameState::getCanvasWidth() {
	return m_canvas_width;
}

float GameState::getCanvasHeight() {
	return m_canvas_height;
}

Level* GameState::getCurrentLevel() {
	return m_current_level;
}

std::vector<std::vector<Cell*>>& GameState::getGrid() {
	return m_grid;
}

std::vector<std::vector<Pipe*>>& GameState::getPipes() {
	return m_pipes;
}

bool GameState::getWaterRunning() {
	return m_water_running;
}

Cell* GameState::getStartCell() {
	return m_start_cell;
}

Cell* GameState::getEndCell() {
	return m_end_cell;
}

int GameState::getNumPipes() {
	return m_num_pipes;
}

int GameState::getRows() {
	return m_rows;
}

int GameState::getCols() {
	return m_cols;
}

bool GameState::getErrorMessage()
{
	return m_error_message;
}

float GameState::getCellSize()
{
	return m_cell_size;
}

std::string GameState::getAssetDir() {
	return m_asset_path;
}

std::string GameState::getFullAssetPath(const std::string& asset) {
	return m_asset_path + asset;
}


//setter
void GameState::setWaterRunning(bool r) {
	m_water_running = r;
}

void GameState::setStartCell(Cell* cell) {
	m_start_cell = cell;
}

void GameState::setEndCell(Cell* cell) {
	m_end_cell = cell;
}

void GameState::setNumPipes(int n) {
	m_num_pipes = n;
}

void GameState::setRows(int r) {
	m_rows = r;
}

void GameState::setCols(int c) {
	m_cols = c;
}

void GameState::setCellSize(float s) {
	m_cell_size = s;
}

void GameState::setErrorMessage(bool e)
{
	m_error_message = e;
}


void GameState::init() {
	m_current_level = new Level();
	m_current_level->init();
}

void GameState::draw() {
	if (!m_current_level)
		return;
	m_current_level->draw();
}

void GameState::update(float dt) {
	if (dt > 500)
		return;
	if (!m_current_level)
		return;
	m_current_level->update(dt);
}