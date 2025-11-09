#include <iostream>
#include <fstream>
#include <json-c/json.h>
#include <cstring>
#include <map>
#include <vector>
#include <memory>
#include "read-zip.hpp"
#include "model.hpp"
#include "generator.hpp"
#include "blocks/blocks.hpp"
#include "compose-stream.hpp"

struct LineInfo {
    const char* srcBlockId;
    const char* srcPortId;
    const char* destBlockId;
    const char* destPortId;
};

void work(json_object *root, std::ostream &os, bool verbose) {
    json_object *state = json_object_object_get(root, "state");

    if (!state) {
        std::cerr << "state object not found in json" << std::endl;
        return;
    }

    enum json_type type;
    std::map<std::string, int> blocks_map;
    std::map<std::string, const char*> port_types;
    std::vector<std::unique_ptr<Block>> blocks;
    std::vector<LineInfo> lines;
    
    json_object_object_foreach(state, key, val) {
        type = json_object_get_type(val);
        if (type == json_type_object) {
            const char* engee_type  = json_object_get_string(json_object_object_get(val, "type"));
//            std::cerr << "object " << key << " is " << engee_type << std::endl;

            if (strcmp(engee_type, "block") == 0) {
                //const char* block_type  = json_object_get_string(json_object_object_get(val, "blockType"));
//                std::cerr << "    block type is " << block_type << std::endl;

                json_object *inputs = json_object_object_get(val, "blockInputs");
                int inputs_length =  json_object_array_length(inputs);
                if (inputs_length) {
//                    std::cerr << "    inputs: ";
                    for (int i = 0; i < inputs_length; i++) {
                        json_object *input = json_object_array_get_idx(inputs, i);
                        const char* port_id = json_object_get_string(json_object_object_get(input, "portID"));
                        const char* port_type = json_object_get_string(json_object_object_get(input, "portType"));
//                        std::cerr << port_id << "(" << port_type << ") ";
                        port_types[port_id] = port_type;
                    }
//                    std::cerr << std::endl;
                }

                json_object *outputs = json_object_object_get(val, "blockOutputs");
                int outputs_length =  json_object_array_length(outputs);
                if (outputs_length) {
//                    std::cerr << "    outputs: ";
                    for (int i = 0; i < outputs_length; i++) {
                        json_object *output = json_object_array_get_idx(outputs, i);
                        const char* port_id = json_object_get_string(json_object_object_get(output, "portID"));
                        const char* port_type = json_object_get_string(json_object_object_get(output, "portType"));
//                        std::cerr << port_id << "(" << port_type << ") ";
                        port_types[port_id] = port_type;
                    }
//                    std::cerr << std::endl;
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
                const char* source_block = json_object_get_string(json_object_object_get(source, "block_id"));
                const char* dest_block = json_object_get_string(json_object_object_get(dest, "block_id"));
                const char* source_port = json_object_get_string(json_object_object_get(source, "port_id"));
                const char* dest_port = json_object_get_string(json_object_object_get(dest, "port_id"));
                
                // std::cerr << "    " << source_port << " --> " << dest_port << std::endl;

                lines.push_back(LineInfo{source_block, source_port, dest_block, dest_port});
            }
        }
    }

    if (verbose) std::cerr << "lines:" << std::endl;
    for (const auto& line: lines) {
        if (!blocks_map.count(line.srcBlockId)) {
            std::cerr << "missing src block " << line.srcBlockId <<", continue" << std::endl;    
            continue;
        }
        if (!blocks_map.count(line.destBlockId)) {
            std::cerr << "missing dest block " << line.destBlockId <<", continue" << std::endl;    
            continue;
        }

        int src_block_index = blocks_map[line.srcBlockId];
        const char* src_port_type = port_types[line.srcPortId];
        
        Block& src_block = *blocks[src_block_index];
        int src_port_id = src_block.getOutputId(src_port_type);
        
        int dest_block_index = blocks_map[line.destBlockId];
        const char* dest_port_type = port_types[line.destPortId];
        Block& dest_block = *blocks[dest_block_index];
        int dest_port_id = dest_block.addInput(dest_port_type, &src_block, src_port_id);

        if (verbose) {
            std::cerr << src_block_index << "." << src_port_id;
            if (src_port_type[0]) {
                std::cerr << "(" << src_port_type << ")";
            }
            std::cerr << " --> " << dest_block_index << "." << dest_port_id << "(" << dest_port_type << ")" << std::endl;
        }
    }
 
    std::vector<std::pair<int, int>> deps;
    for (const auto& b: blocks) {
        if (verbose) b->printInfo();
        // every block push its own deps, so they are sorted by depended element
        b->pushDeps(deps);
    }

    if (verbose) {
        std::cerr << "graph:" << std::endl;
        for (const auto& [k, v]: deps) {
            std::cerr << k << " <-- " << v << std::endl;
        }
    }

    std::vector<int> compute_order;
    bool* used_blocks = new bool[blocks.size()]();
    bool flag = true;
    while (flag) {
        flag = false;
        unsigned long i = 0;
        auto j = deps.begin();
        while (i < blocks.size()) {
            if (!used_blocks[i] && (j >= deps.end() || i < (unsigned)j->first)) {
                used_blocks[i] = true;
                compute_order.push_back(i);
                auto j2 = deps.begin();
                while (j2 < deps.end()) {
                    if ((unsigned)j2->second == i) {
                        j2 = deps.erase(j2);
                    } else {
                        ++j2;
                    }
                }
                flag = true;
                break;
            }
            i++;
            while(j < deps.end() && i > (unsigned)j->first) ++j;            
        }
    }
    
    // check
    for (unsigned i = 0; i < blocks.size(); i++){
        if (!used_blocks[i]) {
            std::cerr << "Warning! non-computed block " << i << std::endl;
        }
    }
    delete[] used_blocks;

    if (verbose) {
        std::cerr << "compute order:" << std::endl;
        for (const auto& k: compute_order) {
            std::cerr << k << " ";
        }
        std::cerr << std::endl;
    }

    // print julia code
    std::cerr << std::endl << " DONE " << std::endl << std::endl;

    Model model = Model(blocks, compute_order);
    generate_julia_code(os, model);
}


int main(int argc, char *argv[]){
    if (argc <= 1) {
        std::cerr << "provide file name" << std::endl;
        return 1;
    }

    int arg_type = 0;
    const char* output_file_name = "-";
    const char* input_file_name = nullptr;
    for (int i = 1; i < argc; i++) {
        const char* arg = argv[i];
        if (arg_type) {
            if (arg_type == 1) {
                output_file_name = arg;
            }
            arg_type = 0;
        } else if (arg[0] == '-') {
            if (!strcmp(arg, "-o")) {
                arg_type = 1;
            } else if (!strcmp(arg, "--version")) {
                std::cerr << "version 0.1 Engee Code Generator" << std::endl;
                return 0;
            }   
            else {
                std::cerr << "unrecognized arg " << arg << std::endl;
                return 1;
            }
        } else {
            if (input_file_name) {
                std::cerr << "two input files" << arg << " " << input_file_name << std::endl;
            } else {
                input_file_name = arg;
            }
        }
    }

    char* buffer = readOneFileFromZip(input_file_name, "root.json");
    
    if (!buffer) {
        std::cerr << "Unzip error" << std::endl;
        return 1;
    }

    json_object *root = json_tokener_parse(buffer);
    delete[] buffer;

    std::ostream &os = std::cout;
    std::fstream out_file;
    ComposeStream compose_stream;
    std::ostream *pos = &os;
    if (output_file_name[0] != '-') {
        out_file.open(output_file_name, std::fstream::out);
        compose_stream.linkStream(out_file);
        compose_stream.linkStream(std::cout);
        pos = &compose_stream;
    }

    work(root, *pos, false);
    
    json_object_put(root);
    return 0;
}

