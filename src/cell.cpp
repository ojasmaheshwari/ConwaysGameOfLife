#include "cell.h"

Cell::Cell()
    : state(Cell::State::DEAD)
{}

Cell::Cell(State stateA)
    : state(stateA)
{}
