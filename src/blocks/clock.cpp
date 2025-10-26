#include "block.hpp"
#include <iostream>

Clock::Clock(int id) : Block(id, "Clock") { id_ = id; }
void Clock::check(void) {}
void Clock::addInput(const char* portName, int blockId, int portId) {}


