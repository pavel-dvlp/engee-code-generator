#include "block.hpp"
#include <iostream>

WorkspaceTo::WorkspaceTo(int id) : Block(id, "WorkspaceTo") {}
void WorkspaceTo::juliaComputeOutput(std::ostream &os) {
    os << "    output = ";
    this->inputs[0].print(os);
    os << ";" << std::endl;
}


WorkspaceFrom::WorkspaceFrom(int id) : Block(id, "WorkspaceFrom") { out_count_ = 1; }
void WorkspaceFrom::juliaComputeOutputExpression(std::ostream &os, int port) {
    os << "input[step, :]";
}

