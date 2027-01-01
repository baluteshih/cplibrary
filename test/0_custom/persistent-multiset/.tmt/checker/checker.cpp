#include "testlib.h"

int main(int argc, char **argv) {
    registerTestlibCmd(argc, argv);
    int pos = 0;
    while (!ans.seekEof()) {
        ++pos;
        if (ouf.seekEof()) {
            quitf(_wa, "Missing answer at token %d", pos);
        }
        if (ouf.readToken() != ans.readToken()) {
            quitf(_wa, "Wrong answer at token %d", pos);
        }
    }
    if (!ouf.seekEof()) {
        quitf(_wa, "Unexpected output after %d tokens", pos);
    }
    quitf(_ok, "Matched %d tokens", pos);
}
