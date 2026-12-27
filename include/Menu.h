#pragma once
#include <iosfwd>
#include <string>
#include "Inventory.h"

// Giao diện dòng lệnh. Nhận istream/ostream để có thể kiểm thử bằng chuỗi giả lập.
class Menu {
public:
    Menu(Inventory& inv, std::istream& in, std::ostream& out, std::string dataFile);
    void run();

private:
    void printMenu() const;
    void addItem();
    void searchItems();
    void checkOutItem();
    void checkInItem();
    void listItems();
    void removeItem();
    void save();
    void load();

    std::string promptLine(const std::string& label);
    int promptInt(const std::string& label, int minVal, int maxVal);

    Inventory& inv_;
    std::istream& in_;
    std::ostream& out_;
    std::string dataFile_;
    bool eof_ = false;
};
