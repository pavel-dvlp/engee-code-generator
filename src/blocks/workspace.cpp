#include "block.hpp"
#include <iostream>

WorkspaceTo::WorkspaceTo(int id) : Block(id, "WorkspaceTo") {}

WorkspaceFrom::WorkspaceFrom(int id) : Block(id, "WorkspaceFrom") { out_count_ = 1; }
void WorkspaceFrom::juliaComputeOutputExpression(std::ostream &os, int port) {
    os << "todo from workspace";
}

