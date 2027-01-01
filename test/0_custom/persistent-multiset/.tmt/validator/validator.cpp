#include "testlib.h"

#include <string>

int main(int argc, char **argv) {
    registerValidation(argc, argv);
    const int q = inf.readInt(1, 100'000, "q");
    inf.readEoln();
    for (int i = 1; i <= q; ++i) {
        inf.readInt(0, i - 1, "v");
        inf.readSpace();
        std::string type = inf.readToken("ADD|DEL|KTH|ASK", "operation");
        inf.readSpace();
        if (type == "KTH") {
            inf.readInt(0, q, "k");
        }
        else {
            inf.readLong(-2'147'483'648LL, 2'147'483'647LL, "x");
        }
        inf.readEoln();
    }
    inf.readEof();
    return 42;
}
