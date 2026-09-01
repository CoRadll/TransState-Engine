#include <iostream>
#include <string>
#include <sstream>
#include "orderSys/domain/init.hpp"

using namespace orderSys;

int main()
{
    std::cout << "Step 1: Creating system..." << std::endl;
    auto domain = domain::createOrderSystem();
    
    std::cout << "Step 2: System created. Entering loop..." << std::endl;
    std::cout << "=== Simple Order System ===" << std::endl;
    std::cout << "Commands: create, pay, ship, confirm, cancel, refund, status, exit" << std::endl;

    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);

        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string cmd;
        uint32_t id;
        iss >> cmd;

        if (cmd == "exit" || cmd == "quit") {
            std::cout << "Bye." << std::endl;
            break;
        }

        if (!(iss >> id)) {
            std::cout << "Error: Missing order ID" << std::endl;
            continue;
        }

        std::cout << "Step 3: Processing command: " << cmd << " " << id << std::endl;
        common::ActionReturn result;
        
        if (cmd == "create") {
            std::cout << "Step 4: Calling doCreate..." << std::endl;
            result = domain.doCreate(id);
            std::cout << "Step 5: doCreate returned" << std::endl;
        } else if (cmd == "pay") {
            result = domain.doPay(id);
        } else if (cmd == "ship") {
            result = domain.doShip(id);
        } else if (cmd == "confirm") {
            result = domain.doConfirm(id);
        } else if (cmd == "cancel") {
            result = domain.doCancel(id);
        } else if (cmd == "refund") {
            result = domain.doRefund(id);
        } else if (cmd == "status") {
            result = domain.doStatus(id);
        } else {
            std::cout << "Unknown command: " << cmd << std::endl;
            continue;
        }

        std::cout << (result.success ? "[OK] " : "[ERR] ") << result.message << std::endl;
    }

    return 0;
}