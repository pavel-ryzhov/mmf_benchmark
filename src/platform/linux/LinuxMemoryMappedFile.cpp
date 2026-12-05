#include "IMemoryMappedFile.h"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdexcept>

class LinuxMemoryMappedFile : public IMemoryMappedFile {
public:
    LinuxMemoryMappedFile(const std::filesystem::path& path, bool readWrite) {
        int flags = readWrite ? O_RDWR : O_RDONLY;
        int prot = readWrite ? (PROT_READ | PROT_WRITE) : PROT_READ;

        fd_ = ::open(path.c_str(), flags);
        if (fd_ == -1) {
            throw std::runtime_error("POSIX: Error in the system call open()");
        }

        struct stat sb;
        if (::fstat(fd_, &sb) == -1) {
            ::close(fd_);
            throw std::runtime_error("POSIX: Error fstat()");
        }
        size_ = static_cast<uint64_t>(sb.st_size);

        data_ = ::mmap(nullptr, size_, prot, MAP_SHARED, fd_, 0);
        if (data_ == MAP_FAILED) {
            ::close(fd_);
            throw std::runtime_error("POSIX: Error mmap()");
        }
    }

    ~LinuxMemoryMappedFile() override {
        if (data_ && data_ != MAP_FAILED) {
            ::munmap(data_, size_);
        }
        if (fd_ != -1) {
            ::close(fd_);
        }
    }

    uint8_t* Data() noexcept override { return static_cast<uint8_t*>(data_); }
    [[nodiscard]] const uint8_t* Data() const noexcept override { return static_cast<const uint8_t*>(data_); }
    [[nodiscard]] uint64_t Size() const noexcept override { return size_; }

    void Sync() override {
        if (data_ && data_ != MAP_FAILED) {
            ::msync(data_, size_, MS_SYNC);
        }
    }

private:
    int fd_ = -1;
    void* data_ = nullptr;
    uint64_t size_ = 0;
};

std::unique_ptr<IMemoryMappedFile> CreateMemoryMappedFile(const std::filesystem::path& path, bool readWrite) {
    return std::make_unique<LinuxMemoryMappedFile>(path, readWrite);
}