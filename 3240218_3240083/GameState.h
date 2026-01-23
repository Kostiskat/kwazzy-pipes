#pragma once
#include <vector>
#include <sgg/graphics.h>

// forward declarations
class Level;
class Cell;
class Pipe;

class GameState {
private:
	static GameState* m_instance;//singleton instance
	GameState();//private constructor

	std::string m_asset_path = "assets\\";//assets path

	//canvas size
	float m_canvas_width = 20.0f;
	float m_canvas_height = 20.0f;

	Level* m_current_level = nullptr;//current level pointer

	std::vector<std::vector<Cell*>> m_grid;//grid of cells
	std::vector<std::vector<Pipe*>> m_pipes;//grid of pipes

	bool m_water_running = false;//water running flag

	Cell* m_start_cell = nullptr; // pointer to start cell
	Cell* m_end_cell = nullptr; // pointer to end cell

	int m_num_pipes = 0; // total number of pipes in the level

	int m_rows = 0; // number of rows
	int m_cols = 0; // number of columns

	float m_cell_size = 0.0f; // size of each cell

	bool m_error_message = false;//error message flag
public:
	~GameState();//destructor


	//getters
	static GameState* getInstance();//get singleton instance

	// get full asset path
	std::string getAssetDir();
	std::string getFullAssetPath(const std::string& asset);

	//get canvas size
	float getCanvasWidth();
	float getCanvasHeight();

	Level* getCurrentLevel();//get current level pointer 

	std::vector<std::vector<Cell*>>& getGrid();//get grid of cells
	std::vector<std::vector<Pipe*>>& getPipes();//get grid of pipes

	bool getWaterRunning();//get water running flag

	Cell* getStartCell();//get start cell pointer
	Cell* getEndCell();//get end cell pointer

	int getNumPipes();//get total number of pipes in the level

	int getRows();//get number of rows
	int getCols();//get number of columns

	float getCellSize();//get size of each cell

	bool getErrorMessage();//get error message flag


	//setter
	void setWaterRunning(bool r);//set water running flag

	void setStartCell(Cell* cell);//set start cell pointer	
	void setEndCell(Cell* cell);//set end cell pointer

	void setNumPipes(int n);//set total number of pipes in the level

	void setRows(int r);//set number of rows
	void setCols(int c);//set number of columns

	void setCellSize(float s);//set size of each cell
	void setErrorMessage(bool e);//set error message flag


	void init();
	void update(float dt);
	void draw();
};
