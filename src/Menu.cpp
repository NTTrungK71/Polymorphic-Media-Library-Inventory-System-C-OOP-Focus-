#include "Menu.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <memory>
#include "AudioTrack.h"
#include "Book.h"
#include "DVD.h"

namespace {
// '|' và ký tự xuống dòng là ký tự phân tách của file lưu -> đổi thành '/' hoặc dấu cách.
std::string sanitize(std::string s) {
    std::replace(s.begin(), s.end(), '|', '/');
    std::replace(s.begin(), s.end(), '\r', ' ');
    return s;
}
}  // namespace

Menu::Menu(Inventory& inv, std::istream& in, std::ostream& out, std::string dataFile)
    : inv_(inv), in_(in), out_(out), dataFile_(std::move(dataFile)) {}

// ---------- Bài 10: nhập liệu ----------
std::string Menu::promptLine(const std::string& label) {
    out_ << label << ": ";
    std::string line;
    if (!std::getline(in_, line)) {        // hết dữ liệu nhập (EOF)
        eof_ = true;
        return "";
    }
    return sanitize(line);
}

int Menu::promptInt(const std::string& label, int minVal, int maxVal) {
    while (!eof_) {
        std::string s = promptLine(label);
        if (eof_) break;
        try {
            std::size_t pos = 0;
            int v = std::stoi(s, &pos);
            if (pos == s.size() && v >= minVal && v <= maxVal) return v;
        } catch (const std::exception&) {
            // không phải số -> hỏi lại
        }
        out_ << "  Invalid input. Enter a number in [" << minVal << ", " << maxVal << "].\n";
    }
    return minVal;
}

void Menu::printMenu() const {
    out_ << "\n===== MEDIA LIBRARY =====\n"
         << " 1. Add item\n"
         << " 2. Search\n"
         << " 3. Check out\n"
         << " 4. Check in\n"
         << " 5. List all\n"
         << " 6. Remove item\n"
         << " 7. Save to file\n"
         << " 8. Load from file\n"
         << " 0. Exit\n";
}

// ---------- Bài 12: vòng lặp chính ----------
void Menu::run() {
    while (!eof_) {
        printMenu();
        int choice = promptInt("Choice", 0, 8);
        if (eof_) break;
        switch (choice) {
            case 1: addItem(); break;
            case 2: searchItems(); break;
            case 3: checkOutItem(); break;
            case 4: checkInItem(); break;
            case 5: listItems(); break;
            case 6: removeItem(); break;
            case 7: save(); break;
            case 8: load(); break;
            case 0: {
                out_ << "Save before exit? (y/n): ";
                std::string answer;
                if (std::getline(in_, answer) && !answer.empty() && (answer[0] == 'y' || answer[0] == 'Y')) {
                    save();
                }
                out_ << "Goodbye!\n";
                return;
            }
        }
    }
}

// ---------- Bài 11: thêm, tìm, liệt kê, xóa ----------
void Menu::addItem() {
    out_ << "Type: 1) Book  2) DVD  3) Audio track\n";
    int type = promptInt("Type", 1, 3);
    if (eof_) return;
    std::string title = promptLine("Title");
    if (eof_) return;
    if (title.empty()) {
        out_ << "  Title must not be empty.\n";
        return;
    }

    std::unique_ptr<MediaItem> item;
    if (type == 1) {
        std::string author = promptLine("Author");
        std::string isbn = promptLine("ISBN");
        item = std::make_unique<Book>(0, title, author, isbn);
    } else if (type == 2) {
        int runtime = promptInt("Runtime (minutes)", 1, 1000);
        std::string rating = promptLine("Rating (e.g. PG-13)");
        item = std::make_unique<DVD>(0, title, runtime, rating);
    } else {
        std::string artist = promptLine("Artist");
        int seconds = promptInt("Duration (seconds)", 1, 100000);
        item = std::make_unique<AudioTrack>(0, title, artist, seconds);
    }
    if (eof_) return;
    int id = inv_.add(std::move(item));    // id 0 nghĩa là «hãy cấp id cho tôi»
    out_ << "  Added with ID " << id << ".\n";
}

void Menu::searchItems() {
    std::string key = promptLine("Keyword (title/author/artist/...)");
    if (eof_) return;
    auto found = inv_.search(key);
    if (found.empty()) {
        out_ << "  No matches.\n";
        return;
    }
    for (const MediaItem* p : found) out_ << *p << '\n';
}

void Menu::listItems() {
    if (inv_.empty()) {
        out_ << "  Inventory is empty.\n";
        return;
    }
    for (const auto& p : inv_.items()) out_ << *p << '\n';
    out_ << "  Total: " << inv_.size() << " item(s).\n";
}

void Menu::removeItem() {
    int id = promptInt("Item ID to remove", 1, 1000000);
    if (eof_) return;
    out_ << (inv_.remove(id) ? "  Removed.\n" : "  Item not found.\n");
}

// ---------- Bài 12: mượn, trả (kèm phí), lưu, nạp ----------
void Menu::checkOutItem() {
    int id = promptInt("Item ID to check out", 1, 1000000);
    if (eof_) return;
    out_ << (inv_.checkOut(id) ? "  Checked out.\n"
                               : "  Failed: item not found or already checked out.\n");
}

void Menu::checkInItem() {
    int id = promptInt("Item ID to check in", 1, 1000000);
    if (eof_) return;
    const MediaItem* item = inv_.findById(id);
    if (!item || !item->isCheckedOut()) {
        out_ << "  Failed: item not found or not checked out.\n";
        return;
    }
    int daysLate = promptInt("Days late (0 if on time)", 0, 3650);
    if (eof_) return;
    double fee = item->calculateLateFee(daysLate);   // hàm ảo: mỗi loại tính một giá
    inv_.checkIn(id);
    out_ << "  Checked in. Late fee: $" << std::fixed << std::setprecision(2) << fee << "\n";
}

void Menu::save() {
    out_ << (inv_.saveToFile(dataFile_) ? "  Saved to " : "  ERROR: cannot write ") << dataFile_ << "\n";
}

void Menu::load() {
    std::size_t skipped = 0;
    if (!inv_.loadFromFile(dataFile_, &skipped)) {
        out_ << "  ERROR: cannot open " << dataFile_ << "\n";
        return;
    }
    out_ << "  Loaded " << inv_.size() << " item(s)";
    if (skipped) out_ << " (" << skipped << " invalid line(s) skipped)";
    out_ << ".\n";
}
