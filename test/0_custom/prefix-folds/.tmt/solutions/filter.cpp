// Count all small elements in the first failing block instead of stopping.
#include "solver.hpp"

int main() {
    return solve<Fault::Filter>();
}
