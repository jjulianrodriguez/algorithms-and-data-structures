#include <iostream>
#include <string>

#include "Controller.hpp"

const std::string DEFAULT_CITY = "Sj";
const std::string CONSOLE_FLAG = "--consola";

void printUsage(const char* program) {
    std::cerr << "Uso: " << program << " [--consola] [ciudad]" << std::endl;
}

int main(int argc, char* argv[]) {
    int first = 1;
    bool consoleMode = false;
    if (argc > 1 && std::string(argv[1]) == CONSOLE_FLAG) {
        consoleMode = true;
        first = 2;
    }

    const int extra = argc - first;
    if (extra > 1) {
        printUsage(argv[0]);
        return 1;
    }

    const std::string city = extra >= 1 ? argv[first] : DEFAULT_CITY;

    Controller controller(city, consoleMode);
    return controller.run();
}
