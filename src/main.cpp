#include <iostream>
#include <string>
#include <sstream>
#include "orderSys/domain/init.hpp"
#include "orderSys/common/logger.hpp"

using namespace orderSys;

int main()
{
    auto domain = domain::createOrderSystem();

    std::cout << "=== Simple Order System ===" << std::endl;
    std::cout << "Commands: create, pay, ship, confirm, cancel, refund, status, list, remove, exit" << std::endl;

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
            common::logger::system("System shutting down.\n\n");
            break;
        }

        common::ActionReturn result;

        // list 不需要 ID，优先处理
        if (cmd == "list") {
            result = domain.doListAll();
            std::cout << (result.success ? "[OK] " : "[ERR] ") << result.message << std::endl;
            continue;
        }

        // 其他命令都需要 ID
        if (!(iss >> id)) {
            std::cout << "Error: Missing order ID" << std::endl;
            continue;
        }

        if (cmd == "create") {
            result = domain.doCreate(id);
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
        } else if (cmd == "remove") {
            result = domain.doRemove(id);
        } else {
            std::cout << "Unknown command: " << cmd << std::endl;
            continue;
        }

        std::cout << (result.success ? "[OK] " : "[ERR] ") << result.message << std::endl;
    }

    return 0;
}