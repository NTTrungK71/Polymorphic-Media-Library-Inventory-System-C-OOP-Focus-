#include <iostream>
#include <string>
#include "Inventory.h"
#include "Menu.h"

int main(int argc, char* argv[]) {
    const std::string dataFile = (argc > 1) ? argv[1] : "data/inventory.csv";

    Inventory inventory;
    std::size_t skipped = 0;
    if (inventory.loadFromFile(dataFile, &skipped)) {
        std::cout << "Loaded " << inventory.size() << " item(s) from " << dataFile;
        if (skipped) std::cout << " (" << skipped << " invalid line(s) skipped)";
        std::cout << "\n";
    } else {
        std::cout << "No existing data at " << dataFile << " - starting empty.\n";
    }

    Menu menu(inventory, std::cin, std::cout, dataFile);
    menu.run();
    return 0;
}
