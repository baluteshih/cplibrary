// Check each block separately and miss a drop at a block boundary.
#include "solver.hpp"

int main() {
    return solve<Fault::NoJoin>();
}
