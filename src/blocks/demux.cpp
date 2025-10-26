#include "block.hpp"
#include <iostream>

Demux::Demux(int id) : Block(id, "Demux") {}
void Demux::check(void) {}
void Demux::addInput(const char* portName, int blockId, int portId) {}


