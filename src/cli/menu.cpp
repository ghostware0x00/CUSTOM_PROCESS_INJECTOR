#include "cli/menu.h"


void Menu::cli(){
    std::wcout << L"---------------------------------" << std::endl;
    std::wcout << L"|0. Exit                         |" << std::endl;
    std::wcout << L"|1. list all processes           |" << std::endl;
    std::wcout << L"|2. memory inspect by PID        |" << std::endl;
    std::wcout << L"|3. process injection            |" << std::endl;
    std::wcout << L"---------------------------------" << std::endl;
}