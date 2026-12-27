#include <iostream>

#include "Status.hpp"

int main() {
    try {
        Status status;
        status.run();
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
}
