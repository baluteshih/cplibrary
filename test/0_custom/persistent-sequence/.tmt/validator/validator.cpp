#include "testlib.h"

#include <string>
#include <vector>

int main(int argc, char **argv) {
    registerValidation(argc, argv);
    const int q = inf.readInt(1, 50'000, "q");
    inf.readEoln();
    std::vector<int> length(q + 1);
    for (int i = 1; i <= q; ++i) {
        int v = inf.readInt(0, i - 1, "v");
        inf.readSpace();
        std::string type = inf.readToken("INS|DEL|REV|REFLECT|ASK", "operation");
        inf.readSpace();
        const int m = length[v];
        length[i] = m;
        if (type == "INS") {
            inf.readInt(0, m, "p");
            inf.readSpace();
            inf.readInt(-10'000, 10'000, "x");
            ++length[i];
        }
        else if (type == "DEL") {
            ensuref(m > 0, "Cannot delete from empty version %d", v);
            inf.readInt(0, m - 1, "p");
            --length[i];
        }
        else {
            int l = inf.readInt(0, m, "l");
            inf.readSpace();
            inf.readInt(l, m, "r");
            if (type == "REFLECT") {
                inf.readSpace();
                inf.readInt(-10'000, 10'000, "b");
            }
        }
        inf.readEoln();
    }
    inf.readEof();
    return 42;
}
