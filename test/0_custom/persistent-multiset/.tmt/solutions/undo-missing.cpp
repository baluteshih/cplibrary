// Roll back a deletion even when the element was absent.
#include "solver.hpp"

int main() {
    return solve<Fault::UndoMissing>();
}
