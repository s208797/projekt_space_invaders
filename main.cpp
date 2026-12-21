#include <cstdlib>
#include <ctime>
#include "aplikacja.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Aplikacja aplikacja;
    aplikacja.run();
    return 0;
}