#include "StandardIOProcessor.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdexcept>

void StandardIOProcessor::ProcessInPlace(const std::filesystem::path& filePath,
                                        const std::vector<uint8_t>& key, 
                                        size_t bufferSize) 
{
    int fd = ::open(filePath.c_str(), O_RDWR);
    if (fd == -1) {
        throw std::runtime_error("POSIX StandardIO: open error");
    }

    std::vector<uint8_t> buffer(bufferSize);
    ssize_t bytesRead = 0;
    uint64_t processed = 0;
    const size_t keyLen = key.size();
    const uint8_t* keyPtr = key.data();

    while ((bytesRead = ::read(fd, buffer.data(), buffer.size())) > 0) {
        size_t k = processed % keyLen;
        for (ssize_t i = 0; i < bytesRead; ++i) {
            buffer[i] ^= keyPtr[k++];
            if (k == keyLen) [[unlikely]] {
                k = 0;
            }
        }

        if (::lseek(fd, -bytesRead, SEEK_CUR) == -1) {
            ::close(fd);
            throw std::runtime_error("POSIX: lseek error");
        }

        ssize_t bytesWritten = ::write(fd, buffer.data(), bytesRead);
        if (bytesWritten != bytesRead) {
            ::close(fd);
            throw std::runtime_error("POSIX: write error");
        }

        processed += bytesRead;
    }


    ::fsync(fd);
    ::close(fd);
}