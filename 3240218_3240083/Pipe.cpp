#include "Pipe.h"
#include "sgg/graphics.h"

Pipe::Pipe(PipeType t, int x, int y, int rotation)//constuctor
    : row(x), col(y), type(t), rotation(rotation) {
    // center position
    this->y = (m_state->getCanvasWidth() / m_state->getRows()) * (row + 1) - 1.0f;
    this->x = (m_state->getCanvasWidth() / m_state->getCols()) * (col + 1) - 1.0f;
}

//virtual functions
void Pipe::draw() {}
void Pipe::update() {}


void Pipe::rotate() {
    if (!(type == PipeType::END_PIPE) && !(type == PipeType::START_PIPE)) {
        graphics::playSound("assets/rotate.wav", 0.15f, false);
        rotation = (rotation + 1) % 4;// Rotate 90 degrees clockwise
    }
}


// Straight Pipe Implementation
StraightPipe::StraightPipe(int x, int y, int rotation)
    : Pipe(PipeType::STRAIGHT, x, y, rotation) {
}

void StraightPipe::draw() {
    if (m_state->getWaterRunning()) {// if water is running
        br.texture = "assets/straight_pipe_water.png";// straight pipe with water texture
    }
    else {
        br.texture = "assets/straight_pipe.png";// straight pipe texture
    }
    float angle = rotation * 90.0f; // 0, 90, 180, 270
    br.outline_opacity = 0.0f;
    graphics::setOrientation(angle);// set orientation
    graphics::drawRect(x, y, m_state->getCellSize(), m_state->getCellSize(), br);// draw straight pipe
    graphics::resetPose();
}

bool StraightPipe::connects(Direction d) const {// check if straight pipe connects with direction d
    if (rotation % 2 == 0) {// vertical
        return d == Direction::up || d == Direction::down;// return true if direction is up or down
    }
    else {// horizontal
        return d == Direction::left || d == Direction::right;// return true if direction is left or right
    }
}


// Corner Pipe Implementation
CornerPipe::CornerPipe(int x, int y, int rotation)
    : Pipe(PipeType::CORNER, x, y, rotation) {
}

void CornerPipe::draw() {
    if (m_state->getWaterRunning()) {
        br.texture = "assets/corner_pipe_water.png";
    }
    else {
        br.texture = "assets/corner_pipe.png";
    }
    float angle = rotation * 90.0f;
    br.outline_opacity = 0.0f;
    graphics::setOrientation(angle);
    graphics::drawRect(x, y, m_state->getCellSize(), m_state->getCellSize(), br);
    graphics::resetPose();
}

bool CornerPipe::connects(Direction d) const {
    if (rotation == 0)// 0 degrees
        return d == Direction::up || d == Direction::right;// return true if direction is up or right
    if (rotation == 1)// 270 degrees
        return d == Direction::left || d == Direction::up;// return true if direction is left or up
    if (rotation == 2)// 180 degrees
        return d == Direction::down || d == Direction::left;// return true if direction is down or left
    if (rotation == 3)// 90 degrees
        return d == Direction::down || d == Direction::right;// return true if direction is down or right

}


// T-Junction Pipe Implementation
TJunctionPipe::TJunctionPipe(int x, int y, int rotation)
    : Pipe(PipeType::T_JUNCTION, x, y, rotation) {
}

void TJunctionPipe::draw() {
    if (m_state->getWaterRunning()) {
        br.texture = "assets/t_junction_pipe_water.png";
    }
    else {
        br.texture = "assets/t_junction_pipe.png";
    }
    float angle = rotation * 90.0f;
    br.outline_opacity = 0.0f;
    graphics::setOrientation(angle);
    graphics::drawRect(x, y, m_state->getCellSize(), m_state->getCellSize(), br);
    graphics::resetPose();
}

bool TJunctionPipe::connects(Direction d) const {
    if (rotation == 0) // 0 degrees
        return d == Direction::up || d == Direction::right || d == Direction::left;
    if (rotation == 1) // 270 degrees
        return d == Direction::left || d == Direction::down || d == Direction::up;
    if (rotation == 2) // 180 degrees
        return d == Direction::down || d == Direction::left || d == Direction::right;
    if (rotation == 3) // 90 degrees
        return d == Direction::right || d == Direction::up || d == Direction::down;
}


// Cross Pipe Implementation
CrossPipe::CrossPipe(int x, int y, int rotation)
    : Pipe(PipeType::CROSS, x, y, rotation) {
}

void CrossPipe::draw() {
    if (m_state->getWaterRunning()) {
        br.texture = "assets/cross_pipe_water.png";
    }
    else {
        br.texture = "assets/cross_pipe.png";
    }
    float angle = rotation * 90.0f;
    br.outline_opacity = 0.0f;
    graphics::setOrientation(angle);
    graphics::drawRect(x, y, m_state->getCellSize(), m_state->getCellSize(), br);
    graphics::resetPose();
}

bool CrossPipe::connects(Direction d) const {
    return true;// cross pipe connects in all directions
}


// Start Pipe Implementation
StartPipe::StartPipe(int x, int y, int rotation)
    : Pipe(PipeType::START_PIPE, x, y, rotation) {
}

void StartPipe::draw() {
    br.texture = "assets/start_pipe.png";
    float angle = rotation * 90.0f;
    br.outline_opacity = 0.0f;
    graphics::setOrientation(angle);
    graphics::drawRect(x, y, m_state->getCellSize(), m_state->getCellSize(), br);
    graphics::resetPose();
}

bool StartPipe::connects(Direction d) const {
    return d == Direction::up;// start pipe only connects upwards
}


//End Pipe Implementation
EndPipe::EndPipe(int x, int y, int rotation)
    : Pipe(PipeType::END_PIPE, x, y, rotation) {
}

void EndPipe::draw() {
    br.texture = "assets/end_pipe.png";
    float angle = rotation * 90.0f;
    br.outline_opacity = 0.0f;
    graphics::setOrientation(angle);
    graphics::drawRect(x, y, m_state->getCellSize(), m_state->getCellSize(), br);
    graphics::resetPose();
}

bool EndPipe::connects(Direction d) const
{
    if (rotation == 3) return d == Direction::left;// 90 degrees
}

