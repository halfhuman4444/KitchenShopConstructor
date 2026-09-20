#include "KitchenCabinet.h"
#include <cmath>

KitchenCabinet::KitchenCabinet() : material("unknown"), sizeX(0),
sizeY(0), sizeZ(0), posX(0), posY(0), posZ(0){
};

KitchenCabinet::KitchenCabinet(const std::string& mat,
                               double sx, double sy, double sz,
                               double px, double py, double pz):
material(mat), sizeX(sx), sizeY(sy), sizeZ(sz),posX(px), posY(py), posZ(pz){
};



void KitchenCabinet::setMaterial(const std::string& mat){material = mat;}
void KitchenCabinet::setSizeX(double sx){if (sx > 0) sizeX = sx;}
void KitchenCabinet::setSizeY(double sy) {if (sy > 0) sizeY = sy;}
void KitchenCabinet::setSizeZ(double sz) {if (sz > 0) sizeZ = sz;}
void KitchenCabinet::setPos(double px, double py, double pz)
{ posX = px, posY = py, posZ = pz;}

bool KitchenCabinet::intersection(const KitchenCabinet& other) const{
    bool intersX = std::abs(posX - other.posX) < (sizeX + other.sizeX)/2;
    bool intersY = std::abs(posY - other.posY) < (sizeY + other.sizeY)/2;
    bool intersZ = std::abs(posZ - other.posZ) < (sizeZ + other.sizeZ)/2;
    return intersX && intersY && intersZ;
}



