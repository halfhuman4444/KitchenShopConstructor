#include "KitchenObject.h"

#include <cmath>
#include <stdexcept>

KitchenObject::KitchenObject()
        : sizeX(1),
          sizeY(1),
          sizeZ(1),
          posX(0),
          posY(0),
          posZ(0) {
}

KitchenObject::KitchenObject(
        double sx, double sy, double sz,
        double px, double py, double pz)
        : sizeX(sx),
          sizeY(sy),
          sizeZ(sz),
          posX(px),
          posY(py),
          posZ(pz) {

    if (sx <= 0 ||
        sy <= 0 ||
        sz <= 0) {
        throw std::invalid_argument("wrong size(s)");
    }

}

double KitchenObject::getSizeX() const {
    return sizeX;
}

double KitchenObject::getSizeY() const {
    return sizeY;
}

double KitchenObject::getSizeZ() const {
    return sizeZ;
}

double KitchenObject::getPosX() const {
    return posX;
}

double KitchenObject::getPosY() const {
    return posY;
}

double KitchenObject::getPosZ() const {
    return posZ;
}

void KitchenObject::setSizeX(double sx) {
    if (sx <= 0) {
        throw std::invalid_argument("wrong size");
    }

    sizeX = sx;
}

void KitchenObject::setSizeY(double sy) {
    if (sy <= 0) {
        throw std::invalid_argument("wrong size");
    }

    sizeY = sy;
}

void KitchenObject::setSizeZ(double sz) {
    if (sz <= 0) {
        throw std::invalid_argument("wrong size");
    }

    sizeZ = sz;
}

void KitchenObject::setPos(double px, double py, double pz) {

    posX = px;
    posY = py;
    posZ = pz;
}

bool KitchenObject::intersection(
        const KitchenObject& other) const {

    constexpr double EPSILON = 1e-9;

    bool intersectsX =
            std::abs(posX - other.posX) <
            (sizeX + other.sizeX) / 2 - EPSILON;

    bool intersectsY =
            std::abs(posY - other.posY) <
            (sizeY + other.sizeY) / 2 - EPSILON;

    bool intersectsZ =
            std::abs(posZ - other.posZ) <
            (sizeZ + other.sizeZ) / 2 - EPSILON;

    return intersectsX && intersectsY && intersectsZ;
}
bool KitchenObject::operator==(const KitchenObject& other) const {
    constexpr double EPSILON = 1e-9;

    return std::abs(sizeX - other.sizeX) < EPSILON &&
           std::abs(sizeY - other.sizeY) < EPSILON &&
           std::abs(sizeZ - other.sizeZ) < EPSILON &&
           std::abs(posX - other.posX) < EPSILON &&
           std::abs(posY - other.posY) < EPSILON &&
           std::abs(posZ - other.posZ) < EPSILON;
}
