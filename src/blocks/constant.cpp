#include "block.hpp"
#include <iostream>

Constant::Constant(int id) : Block(id, "Constant") {};
void Constant::check(void) {}
void Constant::addInput(const char* portName, int blockId, int portId) {}


