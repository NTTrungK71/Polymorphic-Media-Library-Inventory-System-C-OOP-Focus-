#include "MediaFactory.h"
#include <exception>
#include <vector>
#include "AudioTrack.h"
#include "Book.h"
#include "DVD.h"

namespace {
// Tách chuỗi theo ký tự phân cách, GIỮ cả trường rỗng (kể cả trường cuối).
std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> out;
    std::size_t start = 0;
    while (true) {
        std::size_t pos = s.find(delim, start);
        if (pos == std::string::npos) {
            out.push_back(s.substr(start));
            break;
        }
        out.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return out;
}
}  // namespace

namespace MediaFactory {

std::unique_ptr<MediaItem> fromLine(const std::string& line) {
    std::vector<std::string> f = split(line, '|');
    if (f.size() != 6) return nullptr;     // mọi loại đều có đúng 6 trường
    try {
        int id = std::stoi(f[1]);
        bool checkedOut = (f[3] == "1");
        if (f[0] == "BOOK")  return std::make_unique<Book>(id, f[2], f[4], f[5], checkedOut);
        if (f[0] == "DVD")   return std::make_unique<DVD>(id, f[2], std::stoi(f[4]), f[5], checkedOut);
        if (f[0] == "AUDIO") return std::make_unique<AudioTrack>(id, f[2], f[4], std::stoi(f[5]), checkedOut);
    } catch (const std::exception&) {
        // stoi gặp chuỗi không phải số: coi như dòng hỏng
    }
    return nullptr;
}

}  // namespace MediaFactory
