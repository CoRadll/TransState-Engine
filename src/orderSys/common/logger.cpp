#include "orderSys/common/logger.hpp"

#include <fstream>
#include <ctime>
#include <filesystem>
#include <string>

namespace orderSys::common::logger
{
    namespace
    {
        std::string level;
        std::ofstream logFile;

        std::string getTime()
        {
            char buffer[32];
            std::time_t timeNow = std::time(nullptr);
            std::tm* local = std::localtime(&timeNow);
            std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
            return std::string(buffer);
        }

        void writeLog(const std::string& tag, const std::string& message)
        {
            if (!logFile.is_open()) 
                return;
            logFile << "[" << getTime() << "] [" << tag << "] " << message << std::endl;
        }
    }

    void init(const std::string &filePath, const std::string &logLevel)
    {
        level = logLevel;
        if(level == "none")
            return;

        std::filesystem::path p(filePath);
        if (p.has_parent_path()) 
            std::filesystem::create_directories(p.parent_path());

        logFile.open(filePath, std::ios::app);
    }

    void info(uint32_t orderID, const std::string &message)
    {
        if(level != "info")
            return;
        writeLog("INFO", "Order " + std::to_string(orderID) + " " + message);
    }

    void info(const std::string &message)
    {
        if(level != "info")
            return;
        writeLog("INFO", message);
    }

    void error(uint32_t orderID, const std::string &message)
    {
        if(level == "none")
            return;
        writeLog("ERROR", "Order " + std::to_string(orderID) + " " + message);
    }
    void error(const std::string &message)
    {
        if(level == "none")
            return;
        writeLog("ERROR", message);
    }
    void system(const std::string &message)
    {
        if(level == "none")
            return;
        writeLog("SYSTEM", message);
    }
}
