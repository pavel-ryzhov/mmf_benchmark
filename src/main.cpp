#include "Benchmark.h"
#include <iostream>

int main(int argc, char *argv[]) {
    try {
        size_t sizeMB = 200;
        if (argc > 1) {
            sizeMB = std::stoul(argv[1]);
        }
        Benchmark::Run(sizeMB);
    } catch (const std::exception &e) {
        std::cerr << "[ERROR]: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
