#include "ProcessScanner.h"

#include <iostream>

int main() {
    ProcessScanner scanner;
    ProcessManager manager;

    scanner.updateProcesses();
    scanner.outputProcesses();

    DWORD PID;
    std::cout << "enter PID: ";
    std::cin >> PID;

    DWORD errorCode = 0;
    std::cout << (manager.processRestart(PID, errorCode) ? 0 : errorCode);

}
