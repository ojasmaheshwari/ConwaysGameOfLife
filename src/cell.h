#ifndef CELL_H
#define CELL_H

class Cell
{
public:
    Cell();

    enum class State {
        ALIVE = 0, DEAD
    };

    State state;
};

#endif // CELL_H
