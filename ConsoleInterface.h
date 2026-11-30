#pragma once

#include <istream>
#include <ostream>

#include "KitchenPlan.h"

void runConsoleInterface(std::istream& input, std::ostream& output);

void runKitchenMenu(std::istream& input, std::ostream& output,
                    KitchenPlan& plan);

void runShopInterface(std::istream& input, std::ostream& output);
