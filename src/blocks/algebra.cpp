#include "block.hpp"
#include <iostream>

Sum::Sum(int id) : Block(id, "Sum") { out_count_ = 1; }
Product::Product(int id) : Block(id, "Product") {  out_count_ = 1; }

void Sum::juliaComputeOutputExpression(std::ostream &os, int port)
{
    for (auto &input : this->inputs) {
        os << " ." << input.type << " ";
        input.print(os);
    }
}

void Product::juliaComputeOutputExpression(std::ostream &os, int port)
{
    os << "1.0";
    for (auto &input : this->inputs) {
        os << " ." << input.type << " ";
        input.print(os);
    }
}
