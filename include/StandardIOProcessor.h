#pragma once

#include <vector>
#include <cstdint>
#include <filesystem>

class StandardIOProcessor {
public:
    // Потоковая модификация файла на месте (реализуется отдельно под каждую ОС)
    static void ProcessInPlace(
        const std::filesystem::path &filePath,
        const std::vector<uint8_t> &key,
        size_t bufferSize = 64 * 1024
    );
};
