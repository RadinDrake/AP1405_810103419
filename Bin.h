#ifndef BIN_H
#define BIN_H

#include <string>

enum class BinType {
    STANDARD,    
    COLD_STORAGE, 
    DEDICATED    
};

class Bin {
public:
    Bin() = default;
    Bin(const std::string& id, int capacity, BinType type);

    const std::string& getId() const { return id_; }
    int getCapacity() const { return capacity_; }
    BinType getType() const { return type_; }
    int getUsedCapacity() const { return usedCapacity_; }
    int getFreeCapacity() const { return capacity_ - usedCapacity_; }
    double getRetentionFactor() const;
    const std::string& getCurrentFruitType() const { return currentFruitType_; }
    void setCurrentFruitType(const std::string& fruitName) { currentFruitType_ = fruitName; }
    bool isEmpty() const { return usedCapacity_ == 0; }
    void addUsedCapacity(int amount) { usedCapacity_ += amount; }
    void removeUsedCapacity(int amount) { usedCapacity_ -= amount; }
    static bool parseType(const std::string& text, BinType& outType);
    static std::string typeToString(BinType type);

private:
    std::string id_;              
    int capacity_ = 0;            
    BinType type_ = BinType::STANDARD;
    int usedCapacity_ = 0;        
    std::string currentFruitType_; 
};

#endif // BIN_H
