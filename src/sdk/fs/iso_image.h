#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

namespace gowc::iso {

struct Extent {
    uint64_t offset, size;
};

struct Entry {
    std::string name;
    bool dir = false;
    uint64_t size = 0;
    int64_t mtime = 0;
    std::vector<Extent> extents;
    std::vector<uint32_t> children;
};

class Image {
public:
    bool open(const std::filesystem::path& file, std::string* error);
    const Entry* find(const std::string& path) const;
    const Entry& entry(uint32_t i) const { return entries_[i]; }
    const std::filesystem::path& file() const { return file_; }
    void* open_handle() const;
    int64_t read(void* h, const Entry& e, uint64_t off, void* buf, uint64_t n) const;

private:
    std::filesystem::path file_;
    std::vector<Entry> entries_;
    std::unordered_map<std::string, uint32_t> by_path_;
};

}
