#include "sgg/graphics.h"
#include  "Pipe.h"

Cell::Cell(int row, int col) {// constructor
    this->row = row;
    this->col = col;
    // center position
    this->y = (m_state->getCanvasWidth() / m_state->getRows()) * (row + 1) - 1.0f;
    this->x = (m_state->getCanvasWidth() / m_state->getCols()) * (col + 1) - 1.0f;
    if (m_state->getPipes()[row][col] != nullptr) {
        this->pipe = m_state->getPipes()[row][col];
    }
}

Cell::~Cell() {// destructor
    pipe = nullptr;
}


//getters
int Cell::getRow()
{
    return row;
}

int Cell::getCol()
{
    return col;
}

Pipe* Cell::getPipe()
{
    return pipe;
}


void Cell::draw() {
    br.outline_opacity = 0.0f;
    br.fill_opacity = 0.0f;
    if (hovered)// if mouse hovered
        br.fill_opacity = 0.3f;

    graphics::drawRect(x, y, m_state->getCellSize(), m_state->getCellSize(), br);// draw cell

    if (pipe)// if cell has a pipe
        pipe->draw();// draw pipe
}

void Cell::update() {
    //get mouse state
    graphics::MouseState mouse;
    graphics::getMouseState(mouse);

    hovered = contains(graphics::windowToCanvasX(mouse.cur_pos_x), graphics::windowToCanvasY(mouse.cur_pos_y));// check if mouse is inside cell

    if (hovered && mouse.button_left_released && isPipeCell()) {// if mouse clicked and cell has a pipe
        if (pipe->getType() == PipeType::START_PIPE) {//if start pipe is pressed
            m_state->getCurrentLevel()->flowWater();// check if all pipes are connected and flow water
        }
        else if (pipe->getType() == PipeType::END_PIPE) {//if end pipe is pressed
            return;// do nothing
        }
        else if (m_state->getWaterRunning()) {
            m_state->setWaterRunning(false);
            m_state->setErrorMessage(true);
            pipe->rotate();
        }
        else {// rotate pipe
            pipe->rotate();
        }
    }
}


bool Cell::isPipeCell() {// check if cell has a pipe
    return m_state->getPipes()[row][col] != nullptr;// return true if pipe exists
}

bool Cell::contains(float m_x, float m_y) {// check if point (mouse) is inside cell
    return  m_x >= x - (m_state->getCellSize() / 2) &&
        m_x <= x + (m_state->getCellSize() / 2) &&
        m_y >= y - (m_state->getCellSize() / 2) &&
        m_y <= y + (m_state->getCellSize() / 2);
}

void Cell::rotatePipe() {// rotate the pipe in the cell
    if (this->isPipeCell()) {// if cell has a pipe
        this->getPipe()->rotate();// rotate pipe
    }
}

std::vector<Cell*> Cell::getNeighbors() {
    std::vector<Cell*> result;// vector to store neighboring cells
    if (pipe == nullptr) return result;// if no pipe, return empty vector

    int r = this->getRow();// get row
    int c = this->getCol();// get column
    Level* level = m_state->getCurrentLevel();// get current level
    if (!level) return result;// if no level, return empty vector

    // up
    if (pipe->connects(Direction::up) && r > 0) {
        Cell* up = level->getCell(r - 1, c);// get cell above
        if (up && up->isPipeCell() && up->getPipe()->connects(Direction::down)) {// if cell above has a pipe and connects down
            result.push_back(up);// add to result
        }
    }

    // down
    if (pipe->connects(Direction::down) && r < 9) {
        Cell* down = level->getCell(r + 1, c);
        if (down && down->isPipeCell() && down->getPipe()->connects(Direction::up)) {
            result.push_back(down);
        }
    }

    // left
    if (pipe->connects(Direction::left) && c > 0) {
        Cell* left = level->getCell(r, c - 1);
        if (left && left->isPipeCell() && left->getPipe()->connects(Direction::right)) {
            result.push_back(left);
        }
    }

    // right
    if (pipe->connects(Direction::right) && c < 9) {
        Cell* right = level->getCell(r, c + 1);
        if (right && right->isPipeCell() && right->getPipe()->connects(Direction::left)) {
            result.push_back(right);
        }
    }

    return result;
}

