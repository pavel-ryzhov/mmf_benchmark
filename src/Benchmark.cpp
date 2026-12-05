#include "Benchmark.h"
#include <iostream>
#include <fstream>
#include <chrono>

namespace Benchmark {

    void XorTransform(IMemoryMappedFile &mmf, const std::vector<uint8_t> &key) {
        uint8_t *ptr = mmf.Data();
        const size_t keyLen = key.size();
        const uint64_t totalBytes = mmf.Size();
        const uint8_t *keyPtr = key.data();

        size_t k = 0;
        for (uint64_t i = 0; i < totalBytes; ++i) {
            ptr[i] ^= keyPtr[k++];
            if (k == keyLen) [[unlikely]] {
                k = 0;
            }
        }
    }

    void Run(const std::filesystem::path &path, const std::string &keyStr) {
        if (keyStr.empty()) {
            throw std::invalid_argument("Key cannot be empty");
        }

        if (!std::filesystem::exists(path)) {
            throw std::runtime_error("File not found: " + path.string());
        }

        const uintmax_t fileSize = std::filesystem::file_size(path);
        if (fileSize == 0) {
            std::cout << "[*] File is empty (0 bytes). Nothing to process.\n";
            return;
        }

        const std::vector<uint8_t> key(keyStr.begin(), keyStr.end());

        std::cout << "[*] Processing file: " << path.string()
                  << " (" << fileSize << " bytes)...\n";

        const auto t1 = std::chrono::high_resolution_clock::now();
        {
            auto mmf = CreateMemoryMappedFile(path, true);
            XorTransform(*mmf, key);
            // mmf->Sync();
        }
        const auto t2 = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double, std::milli> elapsed = t2 - t1;
        double speedMBs = (static_cast<double>(fileSize) / (1024.0 * 1024.0)) / (elapsed.count() / 1000.0);

        std::cout << "[+] Completed successfully!\n";
        std::cout << "    Time:  " << std::fixed << std::setprecision(2) << elapsed.count() << " ms\n";
        std::cout << "    Speed: " << std::fixed << std::setprecision(2) << speedMBs << " MB/s\n";
    }
}