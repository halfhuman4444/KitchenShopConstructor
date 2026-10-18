
#include "ConsoleInterface.h"

#include <string>

#include "Appliance.h"
#include "KitchenCabinet.h"
#include "KitchenPlan.h"

void runConsoleInterface(std::istream& input, std::ostream& output) {
    double kitchenX;
    double kitchenY;
    double kitchenZ;

    output << "Kitchen planner" << std::endl;
    output << "Kitchen size X Y Z: ";
    input >> kitchenX >> kitchenY >> kitchenZ;

    KitchenPlan plan(kitchenX, kitchenY, kitchenZ);

    while (true) {
        output << std::endl;
        output << "1 - Add kitchen cabinet" << std::endl;
        output << "2 - Add appliance" << std::endl;
        output << "3 - Show kitchen objects" << std::endl;
        output << "4 - Check kitchen conditions" << std::endl;
        output << "0 - Exit" << std::endl;
        output << "Choose an option: ";

        int choice;
        if (!(input >> choice)) {
            return;
        }

        if (choice == 0) {
            output << "Exiting kitchen planner." << std::endl;
            return;
        }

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

            KitchenCabinet cabinet(material, sx, sy, sz, px, py, pz);
            plan.addCabinet(cabinet);

            output << "Kitchen cabinet added." << std::endl;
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

            Appliance appliance(name, sx, sy, sz, px, py, pz);

            output << "Turn appliance on? (1/0): ";
            int turnOn;
            input >> turnOn;

            if (turnOn == 1) {
                appliance.turnOn();
            }

            plan.addAppliance(appliance);

            output << "Appliance added." << std::endl;
        } else if (choice == 3) {
            const auto& cabinets = plan.getCabinets();
            const auto& appliances = plan.getAppliances();

            output << "Kitchen cabinets: " << cabinets.size() << std::endl;

            for (std::size_t i = 0; i < cabinets.size(); ++i) {
                const auto& cabinet = cabinets[i];

                output << "Cabinet " << i + 1 << std::endl;
                output << "Material: " << cabinet.getMaterial() << std::endl;
                output << "Size: "
                       << cabinet.getSizeX() << " "
                       << cabinet.getSizeY() << " "
                       << cabinet.getSizeZ() << std::endl;
                output << "Position: "
                       << cabinet.getPosX() << " "
                       << cabinet.getPosY() << " "
                       << cabinet.getPosZ() << std::endl;
            }

            output << "Appliances: " << appliances.size() << std::endl;

            for (std::size_t i = 0; i < appliances.size(); ++i) {
                const auto& appliance = appliances[i];

                output << "Appliance " << i + 1 << std::endl;
                output << "Name: " << appliance.getName() << std::endl;
                output << "State: "
                       << (appliance.isTurnedOn() ? "ON" : "OFF")
                       << std::endl;
                output << "Size: "
                       << appliance.getSizeX() << " "
                       << appliance.getSizeY() << " "
                       << appliance.getSizeZ() << std::endl;
                output << "Position: "
                       << appliance.getPosX() << " "
                       << appliance.getPosY() << " "
                       << appliance.getPosZ() << std::endl;
            }

            if (cabinets.empty() && appliances.empty()) {
                output << "The kitchen is empty" << std::endl;
            }
        } else if (choice == 4) {
            if (plan.checkConditions()) {
                output << "Kitchen conditions are satisfied" << std::endl;
            } else {
                output << "Kitchen conditions are not satisfied" << std::endl;
            }
        } else {
            output << "Unknown command." << std::endl;
        }
    }
}
