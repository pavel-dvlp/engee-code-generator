#include <iostream>
#include <json-c/json.h>
#include <cstring>
#include <map>
#include <vector>
#include <memory>
#include "read-zip.hpp"
#include "blocks/block.hpp"

void work(json_object *root) {
    json_object *state = json_object_object_get(root, "state");

    if (!state) {
        std::cout << "state object not found in json" << std::endl;
        return;
    }

    enum json_type type;
    std::map<std::string, int> blocks_map;
    std::vector<std::unique_ptr<Block>> blocks;
    
    json_object_object_foreach(state, key, val) {
        type = json_object_get_type(val);
        if (type == json_type_object) {
            const char* engee_type  = json_object_get_string(json_object_object_get(val, "type"));
            std::cout << "object " << key << " is " << engee_type << std::endl;

            if (strcmp(engee_type, "block") == 0) {
                const char* block_type  = json_object_get_string(json_object_object_get(val, "blockType"));
                std::cout << "    block type is " << block_type << std::endl;

                json_object *inputs = json_object_object_get(val, "blockInputs");
                int inputs_length =  json_object_array_length(inputs);
                if (inputs_length) {
                    std::cout << "    inputs: ";
                    for (int i = 0; i < inputs_length; i++) {
                        json_object *input = json_object_array_get_idx(inputs, i);
                        const char* input_port_id = json_object_get_string(json_object_object_get(input, "portID"));
                        std::cout << input_port_id << " ";
                    }
                    std::cout << std::endl;
                }

                json_object *outputs = json_object_object_get(val, "blockOutputs");
                int outputs_length =  json_object_array_length(outputs);
                if (outputs_length) {
                    std::cout << "    outputs: ";
                    for (int i = 0; i < outputs_length; i++) {
                        json_object *output = json_object_array_get_idx(outputs, i);
                        const char* output_port_id = json_object_get_string(json_object_object_get(output, "portID"));
                        std::cout << output_port_id << " ";
                    }
                    std::cout << std::endl;
                }
                
                int i = blocks.size();
                auto block = parseBlock(val, i);
                if (block) {
                    blocks.push_back(std::move(block));
                    blocks_map[key] = i;
                }

            } else if (strcmp(engee_type, "line") == 0) {
                json_object *source = json_object_object_get(val, "source");               
                json_object *dest = json_object_object_get(val, "destination");
                const char* source_port = json_object_get_string(json_object_object_get(source, "port_id"));
                const char* dest_port = json_object_get_string(json_object_object_get(dest, "port_id"));
                
                std::cout << "    " << source_port << " --> " << dest_port << std::endl;
            }
        }
    }

    for (const auto& b: blocks) {
        b->printInfo();
    }

}


int main(int argc, char *argv[]){
    if (argc <= 1) {
        std::cout << "provide file name" << std::endl;
        return 1;
    }

    const char* zipFileName = argv[1]; // Replace with your ZIP file name
    
    char* buffer = readOneFileFromZip(zipFileName, "root.json");
    
    if (!buffer) {
        std::cout << "Unzip error" << std::endl;
        return 1;
    }

    json_object *root = json_tokener_parse(buffer);
    delete[] buffer;

    work(root);

    json_object_put(root);
    return 0;
}

