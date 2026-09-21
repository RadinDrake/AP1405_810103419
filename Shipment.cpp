#include "Shipment.h"

Shipment::Shipment(const std::string& id, DeliveryType deliveryType, const std::string& productName,
                   ProductCategory category, int quantity, double freshness, double decayRate)
    : id_(id), deliveryType_(deliveryType), productName_(productName),
      category_(category), quantity_(quantity), freshness_(freshness), decayRate_(decayRate) {}

bool Shipment::parseDeliveryType(const std::string& text, DeliveryType& outType) {
    if (text == "DIRECT") {
        outType = DeliveryType::DIRECT;
        return true;
    }
    if (text == "BULK") {
        outType = DeliveryType::BULK;
        return true;
    }
    return false;
}

bool Shipment::parseCategory(const std::string& text, ProductCategory& outCategory) {
    if (text == "regular") {
        outCategory = ProductCategory::REGULAR;
        return true;
    }
    if (text == "organic") {
        outCategory = ProductCategory::ORGANIC;
        return true;
    }
    if (text == "greenhouse") {
        outCategory = ProductCategory::GREENHOUSE;
        return true;
    }
    return false;
}