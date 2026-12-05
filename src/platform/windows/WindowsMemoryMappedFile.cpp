#include "IMemoryMappedFile.h"
#include <windows.h>
#include <stdexcept>
#include <string>

class WindowsMemoryMappedFile : public IMemoryMappedFile {
public:
    WindowsMemoryMappedFile(const std::filesystem::path &path, bool readWrite) {
        const DWORD access = readWrite ? (GENERIC_READ | GENERIC_WRITE) : GENERIC_READ;
        const DWORD flProtect = readWrite ? PAGE_READWRITE : PAGE_READONLY;
        const DWORD mapAccess = readWrite ? FILE_MAP_WRITE : FILE_MAP_READ;

        hFile_ = CreateFileW(path.c_str(), access, FILE_SHARE_READ, nullptr,
                             OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile_ == INVALID_HANDLE_VALUE) {
            throw std::runtime_error("WinAPI: Error CreateFileW: " + std::to_string(GetLastError()));
        }

        LARGE_INTEGER li;
        if (!GetFileSizeEx(hFile_, &li)) {
            CloseHandle(hFile_);
            throw std::runtime_error("WinAPI: Error GetFileSizeEx");
        }
        size_ = static_cast<uint64_t>(li.QuadPart);

        hMap_ = CreateFileMappingW(hFile_, nullptr, flProtect, 0, 0, nullptr);
        if (!hMap_) {
            CloseHandle(hFile_);
            throw std::runtime_error("WinAPI: Error CreateFileMappingW: " + std::to_string(GetLastError()));
        }

        data_ = MapViewOfFile(hMap_, mapAccess, 0, 0, 0);
        if (!data_) {
            CloseHandle(hMap_);
            CloseHandle(hFile_);
            throw std::runtime_error("WinAPI: Error MapViewOfFile: " + std::to_string(GetLastError()));
        }
    }

    ~WindowsMemoryMappedFile() override {
        if (data_) UnmapViewOfFile(data_);
        if (hMap_) CloseHandle(hMap_);
        if (hFile_ != INVALID_HANDLE_VALUE) CloseHandle(hFile_);
    }

    uint8_t *Data() noexcept override { return static_cast<uint8_t *>(data_); }
    [[nodiscard]] const uint8_t *Data() const noexcept override { return static_cast<const uint8_t *>(data_); }
    [[nodiscard]] uint64_t Size() const noexcept override { return size_; }

    void Sync() override {
        if (data_) {
            FlushViewOfFile(data_, 0);
        }
        // if (hFile_ != INVALID_HANDLE_VALUE) {
        //     FlushFileBuffers(hFile_);
        // }
    }

private:
    HANDLE hFile_ = INVALID_HANDLE_VALUE;
    HANDLE hMap_ = nullptr;
    void *data_ = nullptr;
    uint64_t size_ = 0;
};

std::unique_ptr<IMemoryMappedFile> CreateMemoryMappedFile(const std::filesystem::path &path, bool readWrite) {
    return std::make_unique<WindowsMemoryMappedFile>(path, readWrite);
}
