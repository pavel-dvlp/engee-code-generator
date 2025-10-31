#include "generator.hpp"

void generate_julia_code(std::ostream &os, Model &model) 
{
    os << "#!/usr/bin/env julia" << std::endl << std::endl;

    os << "using DelimitedFiles" << std::endl << std::endl;
    
    os << "function work();" << std::endl;
    os << "  input = readdlm(stdin);" << std::endl;
    os << "  steps = size(input, 1);" << std::endl;

    os << "  t_step = 0.01;" << std::endl;
    os << "  output = 0.0;" << std::endl;
    
    os << "  # Init states" << std::endl;

    for (Block& block: model.orderedBlocks()) {
        block.juliaInitState(os);
    }

    os << std::endl << "  # Main loop" << std::endl << std::endl;

    os << "  for step in 1:steps" << std::endl;
    os << "    t = t_step * (step - 1);" << std::endl << std::endl;
    for (Block& block: model.orderedBlocks()) {
        block.juliaComputeOutput(os);
    }
    os << std::endl;
    for (Block& block: model.orderedBlocks()) {
        block.juliaEvoluteState(os);
    }
    os << std::endl << "    writedlm(stdout, output');" << std::endl;
    os << "  end" << std::endl;
    os << "end" << std::endl;
    os << std::endl << "work();" << std::endl;
}