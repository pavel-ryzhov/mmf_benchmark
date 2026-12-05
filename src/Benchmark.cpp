#include "Benchmark.h"
#include "StandardIOProcessor.h"
#include <iostream>
#include <fstream>
#include <random>
#include <chrono>
#include <iomanip>
#include <thread>

namespace Benchmark {
    void GenerateDummyFile(const std::filesystem::path &path, size_t sizeInMB) {
        std::cout << "[*] Creating a test file (" << sizeInMB << " MB)..." << std::endl;
        std::ofstream file(path, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Error creating the file: " + path.string());
        }

        std::vector<uint8_t> block(1024 * 1024);
        std::mt19937 gen(1337);
        for (auto &byte: block) {
            byte = static_cast<uint8_t>(gen() % 256);
        }

        for (size_t i = 0; i < sizeInMB; ++i) {
            file.write(reinterpret_cast<const char *>(block.data()), block.size());
        }
    }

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

    void Run(size_t fileSizeMB) {
        const std::filesystem::path testFile = "test_payload.bin";
        const std::vector<uint8_t> key = {'A', 'B', 'A', 'C', 'A', 'B', 'A'};

        GenerateDummyFile(testFile, fileSizeMB);

        std::cout << "\n======================================================\n";
        std::cout << " PERFORMANCE TESTING (File: " << fileSizeMB << " MB)\n";
        std::cout << "======================================================\n";

        // 1. Стандартный ввод-вывод
        std::cout << "\n[1] Launch: Standard input/output (Read + Seek + Write)...\n";
        auto t1 = std::chrono::high_resolution_clock::now();
        StandardIOProcessor::ProcessInPlace(testFile, key);
        auto t2 = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> stdTime = t2 - t1;

        double stdSpeed = static_cast<double>(fileSizeMB) / (stdTime.count() / 1000.0);
        std::cout << "    Time: " << std::fixed << std::setprecision(2) << stdTime.count()
                << " ms (" << stdSpeed << " MB/s)\n";

        std::this_thread::sleep_for(std::chrono::seconds(1));

        // 2. Memory-Mapped File (сопоставление в памяти)
        std::cout << "\n[2] Launch: Memory mapping (MMF Zero-Copy)...\n";
        auto t3 = std::chrono::high_resolution_clock::now();
        {
            auto mmf = CreateMemoryMappedFile(testFile, true);
            XorTransform(*mmf, key);
            // mmf->Sync();
        }
        auto t4 = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> mmfTime = t4 - t3;

        double mmfSpeed = static_cast<double>(fileSizeMB) / (mmfTime.count() / 1000.0);
        std::cout << "    Time: " << std::fixed << std::setprecision(2) << mmfTime.count()
                << " ms (" << mmfSpeed << " MB/s)\n";

        // Итог
        std::cout << "\n------------------------------------------------------\n";
        std::cout << " MMF acceleration: " << std::setprecision(2) << (stdTime.count() / mmfTime.count()) << "x\n";
        std::cout << "------------------------------------------------------\n";

        std::filesystem::remove(testFile);
    }
}
