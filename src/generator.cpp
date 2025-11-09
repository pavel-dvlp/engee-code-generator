#include "generator.hpp"
#include <ctime>

void generate_julia_code(std::ostream &os, Model &model) 
{
    time_t now = time(0);
    // Convert the time_t object to a human-readable string
    char* date_time = ctime(&now);

    os << "#!/usr/bin/env julia" << std::endl;
    os << "#" << std::endl;
    os << "# Generated at " << date_time << std::endl << std::endl;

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