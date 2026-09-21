#include "Bin.h"

Bin::Bin(const std::string& id, int capacity, BinType type)
    : id_(id), capacity_(capacity), type_(type) {}

double Bin::getRetentionFactor() const {
    switch (type_) {
        case BinType::STANDARD:     return 1.0;
        case BinType::COLD_STORAGE: return 0.5;
        case BinType::DEDICATED:    return 0.8;
    }
    return 1.0; 
}

bool Bin::parseType(const std::string& text, BinType& outType) {
    if (text == "standard") {
        outType = BinType::STANDARD;
        return true;
    }
    if (text == "cold_storage") {
        outType = BinType::COLD_STORAGE;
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
        case BinType::COLD_STORAGE: return "cold_storage";
        case BinType::DEDICATED:    return "dedicated";
    }
    return "";
}
