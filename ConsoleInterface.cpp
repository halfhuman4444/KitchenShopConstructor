#include "ConsoleInterface.h"

#include <string>

#include "Appliance.h"
#include "KitchenCabinet.h"

void runConsoleInterface(std::istream& input, std::ostream& output) {
    output << "Kitchen furniture store" << std::endl;
    output << "1 - Kitchen cabinet" << std::endl;
    output << "2 - Appliance" << std::endl;
    output << "Choose object: ";

    int choice;
    input >> choice;

    if (choice == 1) {
        std::string material;
        double sx;
        double sy;
        double sz;
        double px;
        double py;
        double pz;

        output << "Material: ";
        input >> material;

        output << "Size X Y Z: ";
        input >> sx >> sy >> sz;

        output << "Position X Y Z: ";
        input >> px >> py >> pz;

        KitchenCabinet cabinet(
            material, sx, sy, sz, px, py, pz
        );

        output << "Object type: "
               << cabinet.getType() << std::endl;

        output << "Material: "
               << cabinet.getMaterial() << std::endl;

        output << "Size: "
               << cabinet.getSizeX() << " "
               << cabinet.getSizeY() << " "
               << cabinet.getSizeZ() << std::endl;

        output << "Position: "
               << cabinet.getPosX() << " "
               << cabinet.getPosY() << " "
               << cabinet.getPosZ() << std::endl;

    } else if (choice == 2) {
        std::string name;
        double sx;
        double sy;
        double sz;
        double px;
        double py;
        double pz;

        output << "Appliance name: ";
        input >> name;

        output << "Size X Y Z: ";
        input >> sx >> sy >> sz;

        output << "Position X Y Z: ";
        input >> px >> py >> pz;

        Appliance appliance(
            name, sx, sy, sz, px, py, pz
        );

        output << "Turn appliance on? (1/0): ";

        int turnOn;
        input >> turnOn;

        if (turnOn == 1) {
            appliance.turnOn();
        }

        output << "Object type: "<< appliance.getType() << std::endl;

        output << "Name: "<< appliance.getName() << std::endl;

        output << "State: "<< (appliance.isTurnedOn() ? "ON" : "OFF")
               << std::endl;

    } else {
        output << "Unknown command." << std::endl;
    }
}