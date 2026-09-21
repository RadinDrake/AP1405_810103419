#ifndef SHIPMENT_H
#define SHIPMENT_H

#include <string>

enum class DeliveryType {
    DIRECT,
    BULK
};

enum class ProductCategory {
    REGULAR,
    ORGANIC,
    GREENHOUSE
};

class Shipment {
public:
    Shipment() = default;
    Shipment(const std::string& id, DeliveryType deliveryType, const std::string& productName,
             ProductCategory category, int quantity, double freshness, double decayRate);

    const std::string& getId() const { return id_; }
    DeliveryType getDeliveryType() const { return deliveryType_; }
    const std::string& getProductName() const { return productName_; }
    ProductCategory getCategory() const { return category_; }
    int getQuantity() const { return quantity_; }
    double getFreshness() const { return freshness_; }
    double getDecayRate() const { return decayRate_; }

    void setFreshness(double f) { freshness_ = f; }

    void decayInBin(double retentionFactor, int timeUnits);

    void decayInQueue(int timeUnits);

    bool isSpoiled() const { return freshness_ <= 0.0; }

    static bool parseDeliveryType(const std::string& text, DeliveryType& outType);
    static bool parseCategory(const std::string& text, ProductCategory& outCategory);

private:
    std::string id_;
    DeliveryType deliveryType_ = DeliveryType::DIRECT;
    std::string productName_;
    ProductCategory category_ = ProductCategory::REGULAR;
    int quantity_ = 0;
    double freshness_ = 0.0;
    double decayRate_ = 0.0;
};

#endif // SHIPMENT_H