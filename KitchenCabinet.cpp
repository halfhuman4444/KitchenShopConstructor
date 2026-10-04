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

bool KitchenCabinet::intersection(
    const KitchenCabinet& other) const {

    bool intersectsX =
        std::abs(getPosX() - other.getPosX()) <
        (getSizeX() + other.getSizeX()) / 2;

    bool intersectsY =
        std::abs(getPosY() - other.getPosY()) <
        (getSizeY() + other.getSizeY()) / 2;

    bool intersectsZ =
        std::abs(getPosZ()- other.getPosZ()) <
        (getSizeZ() + other.getSizeZ()) / 2;

    return intersectsX && intersectsY && intersectsZ;
}

std::string KitchenCabinet::getType() const {
    return "KitchenCabinet";
}