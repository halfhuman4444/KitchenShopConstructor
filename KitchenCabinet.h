#pragma once

#include <string>

#include "KitchenObject.h"

class KitchenCabinet : public KitchenObject {
private:
    std::string material;

public:
    KitchenCabinet();

    KitchenCabinet(const std::string& mat,
                   double sx, double sy, double sz,
                   double px, double py, double pz);

    KitchenCabinet(const KitchenCabinet& other) = default;

    std::string getMaterial() const;

    void setMaterial(const std::string& mat);

    bool intersection(const KitchenCabinet& other) const;

    std::string getType() const override;
};