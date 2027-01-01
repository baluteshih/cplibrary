// Update block totals but forget to reflect the elements on a later cut.
#include "solver.hpp"

int main() {
    return solve<Fault::Stale>();
}
