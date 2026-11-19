#ifndef CELL_H
#define CELL_H

class Cell
{
public:
    enum class State {
        ALIVE = 0, DEAD
    };

    Cell();
    Cell(State stateA);

    State state;
};

#endif // CELL_H
