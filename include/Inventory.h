#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include "MediaItem.h"

class Inventory {
public:
    // --- Bài 7: sao chép sâu (Quy tắc năm) ---
    Inventory() = default;
    Inventory(const Inventory& other);
    Inventory& operator=(const Inventory& other);
    Inventory(Inventory&&) noexcept = default;
    Inventory& operator=(Inventory&&) noexcept = default;
    ~Inventory() = default;

    // --- Bài 5 ---
    int add(std::unique_ptr<MediaItem> item);
    bool remove(int id);
    MediaItem* findById(int id);
    const MediaItem* findById(int id) const;
    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }
    const std::vector<std::unique_ptr<MediaItem>>& items() const { return items_; }

    // --- Bài 6 ---
    std::vector<const MediaItem*> search(const std::string& keyword) const;
    bool checkOut(int id);
    bool checkIn(int id);

    // --- Bài 9 (cài đặt trong InventoryIO.cpp) ---
    bool saveToFile(const std::string& path) const;
    bool loadFromFile(const std::string& path, std::size_t* skipped = nullptr);

private:
    std::vector<std::unique_ptr<MediaItem>> items_;
    int nextId_ = 1;
};
