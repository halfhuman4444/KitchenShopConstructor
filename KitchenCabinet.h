#pragma once

#include <istream>
#include <ostream>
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

    const std::string& getMaterial() const;

    void setMaterial(const std::string& mat);

    std::string getType() const override;

    bool operator==(const KitchenCabinet& other) const;
};

std::ostream& operator<<(std::ostream& out, const KitchenCabinet& cabinet);
std::istream& operator>>(std::istream& in, KitchenCabinet& cabinet);
