#include "testlib.h"

#include <string>

int main(int argc, char **argv) {
    registerValidation(argc, argv);
    const int limit = 1'000'000'000;
    const int n = inf.readInt(1, 100'000, "n");
    inf.readSpace();
    const int q = inf.readInt(1, 100'000, "q");
    inf.readEoln();
    for (int i = 0; i < n; ++i) {
        if (i) {
            inf.readSpace();
        }
        inf.readInt(-limit, limit, "a");
    }
    inf.readEoln();
    for (int i = 0; i < q; ++i) {
        std::string type = inf.readToken("FOLD|RUN", "operation");
        inf.readSpace();
        int nonempty = int(type == "RUN");
        int l = inf.readInt(0, n - nonempty, "l");
        inf.readSpace();
        inf.readInt(l + nonempty, n, "r");
        if (type == "FOLD") {
            inf.readSpace();
            inf.readInt(-limit, limit, "x");
        }
        inf.readEoln();
    }
    inf.readEof();
    return 42;
}
