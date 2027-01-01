// Reorder blocks but keep using their original weights after a reversal.
#include "solver.hpp"

int main() {
    return solve<Fault::ReverseSum>();
}
