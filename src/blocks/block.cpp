#include "block.hpp"
#include <iostream>
#include <cstring>

void Block::printInfo() {
    std::printf("%s(id=%d)\n", this->type(), this->id());
}

std::unique_ptr<Block> parseBlock(json_object* json, int i) {
    const char* block_type  = json_object_get_string(json_object_object_get(json, "blockType"));
    if (strcmp(block_type, "Clock") == 0) {
        return std::make_unique<Clock>(i);
    } else if (strcmp(block_type, "Constant") == 0) {
        return std::make_unique<Constant>(i);
    } else if (strcmp(block_type, "Terminator") == 0) {
        return std::make_unique<Terminator>(i);
    } else if (strcmp(block_type, "Integrator") == 0) {
        return std::make_unique<Integrator>(i);
    } else if (strcmp(block_type, "Trigonometry") == 0) {
        return std::make_unique<Trigonometry>(i);
    } else if (strcmp(block_type, "Gain") == 0) {
        return std::make_unique<Gain>(i);
    } else if (strcmp(block_type, "Sum") == 0) {
        return std::make_unique<Sum>(i);
    } else if (strcmp(block_type, "Product") == 0) {
        return std::make_unique<Product>(i);
    } else if (strcmp(block_type, "Mux") == 0) {
        return std::make_unique<Mux>(i);
    } else if (strcmp(block_type, "Demux") == 0) {
        return std::make_unique<Demux>(i);
    }
    std::printf("Unsupported block %s\n", block_type);
    return std::unique_ptr<Block>(nullptr);
}