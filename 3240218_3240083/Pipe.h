#pragma once
#include "GameObject.h"
#include "GameState.h"
#include "Level.h"

enum class Direction {// direction enum
    up,
    right,
    down,
    left
};

enum class PipeType {// pipe type enum
    STRAIGHT,
    CORNER,
    T_JUNCTION,
    CROSS,
    START_PIPE,
    END_PIPE,
};

class Pipe : public GameObject {
protected:
    PipeType type;// type of pipe
    // grid position
    int row;
    int col;
    // position
    int x;
    int y;
    int rotation = 0; // 0-3
    graphics::Brush br;// brush for drawing
public:
    Pipe(PipeType type, int row, int col, int rotation = 0);// constructor
    ~Pipe() = default;// destructor

    virtual void draw();
    virtual void update();

    virtual bool connects(Direction d) const = 0;//check if pipe connects with direction d
    void rotate();//rotate pipe
    PipeType getType() const { return type; }//getter for type
};

class StraightPipe : public Pipe { // straight pipe
public:
    StraightPipe(int x, int y, int rotation = 0);// constructor
    void draw() override;
    bool connects(Direction d) const override;//check if pipe connects with direction d
};

class CornerPipe : public Pipe {// corner pipe
public:
    CornerPipe(int x, int y, int rotation = 0);
    void draw() override;
    bool connects(Direction d) const override;
};

class TJunctionPipe : public Pipe {// T-junction pipe
public:
    TJunctionPipe(int x, int y, int rotation = 0);
    void draw() override;
    bool connects(Direction d) const override;
};

class CrossPipe : public Pipe {// cross pipe
public:
    CrossPipe(int x, int y, int rotation = 0);
    void draw() override;
    bool connects(Direction d) const override;
};

class StartPipe : public Pipe {// Start Pipe
public:
    StartPipe(int x, int y, int rotation = 0);
    void draw() override;
    bool connects(Direction d) const override;
};

class EndPipe : public Pipe {// End Pipe
public:
    EndPipe(int x, int y, int rotation = 0);
    void draw() override;
    bool connects(Direction d) const override;
};