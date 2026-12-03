#pragma once

#include <memory>
#include <filesystem>

// Абстрактный интерфейс отображения файла в память
class IMemoryMappedFile {
public:
    virtual ~IMemoryMappedFile() = default;

    virtual uint8_t *Data() noexcept = 0;

    [[nodiscard]] virtual const uint8_t *Data() const noexcept = 0;

    [[nodiscard]] virtual uint64_t Size() const noexcept = 0;

    virtual void Sync() = 0;
};

// Фабричный метод (реализуется отдельно под каждую ОС)
std::unique_ptr<IMemoryMappedFile> CreateMemoryMappedFile(
    const std::filesystem::path &path,
    bool readWrite = true
);
