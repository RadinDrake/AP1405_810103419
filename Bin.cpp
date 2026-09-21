#include "Bin.h"

Bin::Bin(const std::string& id, int capacity, BinType type)
    : id_(id), capacity_(capacity), type_(type) {}

double Bin::getRetentionFactor() const {
    switch (type_) {
        case BinType::STANDARD:     return 1.0;
        case BinType::STORAGE_COLD: return 0.5;
        case BinType::DEDICATED:    return 0.8;
    }
    return 1.0; 
}

bool Bin::parseType(const std::string& text, BinType& outType) {
    if (text == "standard") {
        outType = BinType::STANDARD;
        return true;
    }
    if (text == "storage_cold") {
        outType = BinType::STORAGE_COLD;
        return true;
    }
    if (text == "dedicated") {
        outType = BinType::DEDICATED;
        return true;
    }
    return false; 
}

std::string Bin::typeToString(BinType type) {
    switch (type) {
        case BinType::STANDARD:     return "standard";
        case BinType::STORAGE_COLD: return "storage_cold";
        case BinType::DEDICATED:    return "dedicated";
    }
    return "";
}
