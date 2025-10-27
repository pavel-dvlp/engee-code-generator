#include "block.hpp"
#include <json-c/json.h>

std::unique_ptr<Block> parseBlock(json_object* json, int i);
