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
        throw std::runtime_error("POSIX StandardIO: Ошибка open()");
    }

    std::vector<uint8_t> buffer(bufferSize);
    ssize_t bytesRead = 0;
    uint64_t processed = 0;

    while ((bytesRead = ::read(fd, buffer.data(), buffer.size())) > 0) {
        for (ssize_t i = 0; i < bytesRead; ++i) {
            buffer[i] ^= key[(processed + i) % key.size()];
        }

        ::lseek(fd, -bytesRead, SEEK_CUR);
        ::write(fd, buffer.data(), bytesRead);
        processed += bytesRead;
    }

    ::fsync(fd);
    ::close(fd);
}