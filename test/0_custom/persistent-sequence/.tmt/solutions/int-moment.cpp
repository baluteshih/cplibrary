// Keep only the low 32 bits of the signed weighted sum.
#include "solver.hpp"

int main() {
    return solve<Fault::Narrow>();
}
