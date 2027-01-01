// Sum block moments without adjusting the weights of following blocks.
#include "solver.hpp"

int main() {
    return solve<Fault::NoShift>();
}
