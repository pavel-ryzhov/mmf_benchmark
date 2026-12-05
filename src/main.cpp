#include "Benchmark.h"
#include <iostream>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << (argc > 0 ? argv[0] : "mmf") << " <file_path> <key>\n";
        return 1;
    }

    try {
        std::filesystem::path filePath = argv[1];
        std::string key = argv[2];

        Benchmark::Run(filePath, key);
    } catch (const std::exception &e) {
        std::cerr << "[ERROR]: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}