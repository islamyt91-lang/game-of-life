// Lanceur des tests unitaires (make tests && ./run_tests)
#include "GameTester.h"

int main() {
    GameTester tester;
    return tester.runAll() ? 0 : 1;
}
