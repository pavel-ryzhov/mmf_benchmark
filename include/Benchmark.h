#pragma once

#include "IMemoryMappedFile.h"
#include <vector>
#include <filesystem>

namespace Benchmark {
    // Генерация тестового бинарного файла заданного объема (в МБ)
    void GenerateDummyFile(const std::filesystem::path &path, size_t sizeInMB);

    // Модификация отображенного буфера памяти (XOR-алгоритм)
    void XorTransform(IMemoryMappedFile &mmf, const std::vector<uint8_t> &key);

    // Запуск сравнительного тестирования
    void Run(size_t fileSizeMB);
}
