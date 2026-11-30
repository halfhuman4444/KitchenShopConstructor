#pragma once

#include <string>

class KitchenObject {
private:
    double sizeX;
    double sizeY;
    double sizeZ;

    double posX;
    double posY;
    double posZ;

public:
    KitchenObject();

    KitchenObject(double sx, double sy, double sz,
                  double px, double py, double pz);

    KitchenObject(const KitchenObject& other) = default;

    virtual ~KitchenObject() = default;

    double getSizeX() const;
    double getSizeY() const;
    double getSizeZ() const;

    double getPosX() const;
    double getPosY() const;
    double getPosZ() const;

    void setSizeX(double sx);
    void setSizeY(double sy);
    void setSizeZ(double sz);

    void setPos(double px, double py, double pz);

    virtual bool intersection(const KitchenObject& other) const;

    bool operator==(const KitchenObject& other) const;
    virtual std::string getType() const = 0;
};
