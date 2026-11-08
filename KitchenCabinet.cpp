#include "KitchenCabinet.h"

#include <stdexcept>

KitchenCabinet::KitchenCabinet()
        : KitchenObject(),
          material("unknown") {
}

KitchenCabinet::KitchenCabinet(
        const std::string& mat,
        double sx, double sy, double sz,
        double px, double py, double pz)
        : KitchenObject(sx, sy, sz, px, py, pz),
          material(mat) {

    if (material.empty()) {
        throw std::invalid_argument("wromg material");
    }
}

const std::string& KitchenCabinet::getMaterial() const {
    return material;
}

void KitchenCabinet::setMaterial(const std::string& mat) {
    if (mat.empty()) {
        throw std::invalid_argument("wrong material");
    }
    material = mat;
}

std::string KitchenCabinet::getType() const {
    return "KitchenCabinet";
}