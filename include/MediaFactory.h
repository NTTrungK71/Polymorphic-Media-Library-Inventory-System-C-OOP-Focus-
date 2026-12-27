#pragma once
#include <memory>
#include <string>
#include "MediaItem.h"

namespace MediaFactory {
// Tạo đúng ấn phẩm từ một dòng text. Trả về nullptr nếu dòng sai định dạng.
std::unique_ptr<MediaItem> fromLine(const std::string& line);
}
