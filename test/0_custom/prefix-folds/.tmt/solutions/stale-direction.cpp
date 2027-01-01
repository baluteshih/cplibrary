// Use forward run information even in a reversed block.
#include "solver.hpp"

int main() {
    return solve<Fault::Stale>();
}
