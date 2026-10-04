#include "KitchenObject.h"

KitchenObject::KitchenObject()
    : sizeX(0),
      sizeY(0),
      sizeZ(0),
      posX(0),
      posY(0),
      posZ(0) {
}

KitchenObject::KitchenObject(double sx, double sy, double sz,
                             double px, double py, double pz)
    : sizeX(sx > 0 ? sx : 0),
      sizeY(sy > 0 ? sy : 0),
      sizeZ(sz > 0 ? sz : 0),
      posX(px),
      posY(py),
      posZ(pz) {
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
    if (sx > 0) {
        sizeX = sx;
    }
}

void KitchenObject::setSizeY(double sy) {
    if (sy > 0) {
        sizeY = sy;
    }
}

void KitchenObject::setSizeZ(double sz) {
    if (sz > 0) {
        sizeZ = sz;
    }
}

void KitchenObject::setPos(double px, double py, double pz) {
    posX = px;
    posY = py;
    posZ = pz;
}