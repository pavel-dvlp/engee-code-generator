#include "block.hpp"
#include <iostream>

Terminator::Terminator(int id) : Block(id, "Terminator") {}
void Terminator::check(void) {}
void Terminator::addInput(const char* portName, int blockId, int portId) {}


