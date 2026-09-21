#include "Warehouse.h"
#include <cctype>

bool Warehouse::parseCapacity(const std::string& text, int& outCapacity) {
    if (text.empty()) return false;
    size_t i = 0;
    bool negative = false;
    if (text[0] == '-' || text[0] == '+') {
        negative = (text[0] == '-');
        i = 1;
    }
    if (i >= text.size()) return false; // just a sign, no digits
    for (size_t j = i; j < text.size(); ++j) {
        if (!std::isdigit(static_cast<unsigned char>(text[j]))) {
            return false; // not a valid integer at all
        }
    }
    long long value = std::stoll(text);
    (void)negative;
    if (value <= 0) return false; 
    outCapacity = static_cast<int>(value);
    return true;
}

std::string Warehouse::handleCreateBin(const std::vector<std::string>& args) {
    if (args.size() != 3) {
        return "Error: Invalid capacity";
    }
    const std::string& binId = args[0];
    const std::string& capacityText = args[1];
    const std::string& typeText = args[2];
    if (bins_.find(binId) != bins_.end()) {
        return "Error: A bin with this ID already exists";
    }
    BinType type;
    if (!Bin::parseType(typeText, type)) {
        return "Error: Invalid bin type";
    }
    int capacity;
    if (!parseCapacity(capacityText, capacity)) {
        return "Error: Invalid capacity";
    }
    bins_.emplace(binId, Bin(binId, capacity, type));
    return "Success: Storage bin " + binId + " created successfully";
}

std::string Warehouse::handleCommand(const std::vector<std::string>& tokens) {
    if (tokens.empty()) return "";
    const std::string& command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "create_bin") {
        return handleCreateBin(args);
    }
    return "Error: Unknown command";
}
