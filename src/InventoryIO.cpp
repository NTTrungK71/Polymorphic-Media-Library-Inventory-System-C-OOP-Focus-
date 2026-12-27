#include <fstream>
#include "Inventory.h"
#include "MediaFactory.h"

bool Inventory::saveToFile(const std::string& path) const {
    std::ofstream ofs(path);
    if (!ofs) return false;
    ofs << "# MediaLibrary v1: type|id|title|checkedOut|fields...\n";
    for (const auto& p : items_) {
        ofs << p->serialize() << '\n';
    }
    return static_cast<bool>(ofs);         // false nếu ghi bị lỗi giữa chừng
}

bool Inventory::loadFromFile(const std::string& path, std::size_t* skipped) {
    std::ifstream ifs(path);
    if (!ifs) return false;

    items_.clear();
    nextId_ = 1;
    std::size_t bad = 0;

    std::string line;
    while (std::getline(ifs, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // file kiểu Windows
        if (line.empty() || line[0] == '#') continue;                // dòng trống, chú thích
        auto item = MediaFactory::fromLine(line);
        if (item) add(std::move(item));
        else ++bad;
    }
    if (skipped) *skipped = bad;
    return true;
}
