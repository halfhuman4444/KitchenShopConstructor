#include "KitchenCabinet.h"

#include <cmath>

KitchenCabinet::KitchenCabinet()
    : KitchenObject(),
      material("unknown") {
}

KitchenCabinet::KitchenCabinet(const std::string& mat,
                               double sx, double sy, double sz,
                               double px, double py, double pz)
    : KitchenObject(sx, sy, sz, px, py, pz),
      material(mat) {
}

std::string KitchenCabinet::getMaterial() const {
    return material;
}

void KitchenCabinet::setMaterial(const std::string& mat) {
    material = mat;
}

std::string KitchenCabinet::getType() const {
    return "KitchenCabinet";
}