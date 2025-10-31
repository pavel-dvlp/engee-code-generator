#include "block.hpp"
#include "blocks.hpp"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <string>

void InputPortInfo::print(std::ostream &os) {
    this->foreignBlock->printOutVar(os, this->foreignPortId);
}

void Block::printInfo() {
    std::cout << std::setw(4) << this->id() << " " << this->type() << "( " ;
    
    for (const auto& input: this->inputs) {
        std::cout << "[" << input.type << "] <-- " << input.foreignBlock->id() << "." << input.foreignPortId << ", ";
    }

    std::cout <<  " )" << std::endl;
}

int Block::addInput(const char* portType, Block* foreignBlock, int foreignPortId) {
    this->inputs.push_back(InputPortInfo{std::string(portType), foreignBlock, foreignPortId});
    return this->inputs.size() - 1;
}

void Block::juliaEvoluteState(std::ostream &os) { 
    if (!this->has_state_) return;

    os << "    ";
    this->printStateVar(os); 
    os << " = "; 
    this->juliaEvoluteStateExpression(os);
    os << ";" << std::endl;
};

void Block::juliaComputeOutput(std::ostream &os) { 
    for (int i = 0; i < this->out_count_; i++) {
        os << "    ";
        this->printOutVar(os, i); 
        os << " = "; 
        this->juliaComputeOutputExpression(os, i);
        os << ";" << std::endl;
    }
};

void Block::pushDeps(std::vector<std::pair<int, int>> &deps) {
    for (const auto& input: this->inputs) {
        deps.emplace_back(this->id(), input.foreignBlock->id());
    }
};

StatefullBlock::StatefullBlock(int id, const char* type, std::string julia_init_state)
    :Block(id, type), julia_init_state_(julia_init_state) { has_state_ = true; };

void StatefullBlock::pushDeps(std::vector<std::pair<int, int>> &deps) {};

void StatefullBlock::juliaInitState(std::ostream &os) {
    os << "  ";
    this->printStateVar(os); 
    os << " = " << julia_init_state_ << ";" << std::endl; 
}; 

Source::Source(int id, const char* type, std::string julia_expr)
    :Block(id, type), julia_expr_(julia_expr) { out_count_ = 1; };

void Source::juliaComputeOutputExpression(std::ostream &os, int port) {
    os << julia_expr_;
};

std::unique_ptr<Block> parseBlock(json_object* json, int i) {
    const char* block_type  = json_object_get_string(json_object_object_get(json, "blockType"));
    json_object* block_values  = json_object_object_get(json, "blockValues");
    if (strcmp(block_type, "Clock") == 0) {
        return std::make_unique<Source>(i, "Clock", "t");
    } else if (strcmp(block_type, "Constant") == 0) {
        const char* value = json_object_get_string(json_object_object_get(block_values, "Value"));
        return std::make_unique<Source>(i, "Constant", value);
    } else if (strcmp(block_type, "Terminator") == 0) {
        return std::make_unique<Block>(i, "Terminator");
    } else if (strcmp(block_type, "Integrator") == 0) {
        const char* state = json_object_get_string(json_object_object_get(block_values, "InitialCondition"));
        return std::make_unique<Integrator>(i, state);
    } else if (strcmp(block_type, "SecondOrderIntegrator") == 0) {
        const char* icx = json_object_get_string(json_object_object_get(block_values, "ICX"));
        const char* icdxdt = json_object_get_string(json_object_object_get(block_values, "ICDXDT"));
        auto state = std::string("[ ") + icx + ", " + icdxdt + " ]";
        return std::make_unique<Integrator2>(i, state);
    } else if (strcmp(block_type, "Trigonometry") == 0) {
        const char* op = json_object_get_string(json_object_object_get(block_values, "Operator"));
        return std::make_unique<JuliaFunction>(i, "Trigonometry", op);
    } else if (strcmp(block_type, "Gain") == 0) {
        const char* gain = json_object_get_string(json_object_object_get(block_values, "Gain"));
        return std::make_unique<Gain>(i, gain);
    } else if (strcmp(block_type, "Sum") == 0) {
        return std::make_unique<Sum>(i);
    } else if (strcmp(block_type, "Product") == 0) {
        return std::make_unique<Product>(i);
    } else if (strcmp(block_type, "Mux") == 0) {
        const char* inputs = json_object_get_string(json_object_object_get(block_values, "Inputs"));
        return std::make_unique<Mux>(i, std::atoi(inputs));
    } else if (strcmp(block_type, "Demux") == 0) {
        const char* inputs = json_object_get_string(json_object_object_get(block_values, "Outputs"));
        return std::make_unique<Demux>(i, std::atoi(inputs));
    } else if (strcmp(block_type, "FromWorkspace") == 0) {
        return std::make_unique<WorkspaceFrom>(i);
    } else if (strcmp(block_type, "ToWorkspace") == 0) {
        return std::make_unique<WorkspaceTo>(i);
    }
    std::printf("Unsupported block %s\n", block_type);
    return std::unique_ptr<Block>(nullptr);
}