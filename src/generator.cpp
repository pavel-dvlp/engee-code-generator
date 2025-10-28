#include "generator.hpp"

void generate_julia_code(std::ostream &os, Model &model) 
{
    os << "#! julia" << std::endl << std::endl;
    os << "t_max = 10.0;" << std::endl;
    os << "t_step = 0.01;" << std::endl;
    os << "steps = round(t_max / t_step);" << std::endl << std::endl;

    os << "# Init states" << std::endl;

    for (Block& block: model.orderedBlocks()) {
        block.juliaInitState(os);
    }

    os << std::endl << "# Main loop" << std::endl << std::endl;

    os << "for step in 0:steps" << std::endl;
    os << "  t = t_step * step;" << std::endl << std::endl;
    for (Block& block: model.orderedBlocks()) {
        block.juliaComputeOutput(os);
    }
    os << std::endl;
    for (Block& block: model.orderedBlocks()) {
        block.juliaEvoluteState(os);
    }
    os<< "end" << std::endl;
}