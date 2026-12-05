#pragma once

#include "IMemoryMappedFile.h"
#include <vector>
#include <filesystem>

namespace Benchmark {
    // Модификация отображенного буфера памяти (XOR-алгоритм)
    void XorTransform(IMemoryMappedFile &mmf, const std::vector<uint8_t> &key);

    // Запуск обработки файла с замером производительности
    void Run(const std::filesystem::path &path, const std::string &key);
}
