#include "StandardIOProcessor.h"
#include <windows.h>
#include <stdexcept>
#include <string>

void StandardIOProcessor::ProcessInPlace(const std::filesystem::path &filePath,
                                         const std::vector<uint8_t> &key,
                                         size_t bufferSize) {
    HANDLE hFile = CreateFileW(filePath.c_str(), GENERIC_READ | GENERIC_WRITE,
                                     0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        throw std::runtime_error("WinAPI StandardIO: Ошибка открытия файла");
    }

    std::vector<uint8_t> buffer(bufferSize);
    DWORD bytesRead = 0;
    DWORD bytesWritten = 0;
    uint64_t processed = 0;

    while (ReadFile(hFile, buffer.data(), buffer.size(), &bytesRead, nullptr) && bytesRead > 0) {
        for (DWORD i = 0; i < bytesRead; ++i) {
            buffer[i] ^= key[(processed + i) % key.size()];
        }

        LARGE_INTEGER offset;
        offset.QuadPart = -static_cast<LONGLONG>(bytesRead);
        SetFilePointerEx(hFile, offset, nullptr, FILE_CURRENT);

        WriteFile(hFile, buffer.data(), bytesRead, &bytesWritten, nullptr);
        processed += bytesRead;
    }

    FlushFileBuffers(hFile);
    CloseHandle(hFile);
}
