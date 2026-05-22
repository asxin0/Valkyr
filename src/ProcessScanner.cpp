#include <windows.h>
#include <TlHelp32.h>
#include <iomanip>
#include <iostream>
#include <vector>

class ProcessScanner {
    std::vector<PROCESSENTRY32> processes;

    public:
        void updateProcesses() {
            HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

            PROCESSENTRY32 process;
            process.dwSize = sizeof(PROCESSENTRY32);

            processes.clear();
            
            if (Process32First(snap, &process)) {
                processes.push_back(process);

                while (Process32Next(snap, &process)) {
                    processes.push_back(process);
                }
            }
        }

        void outputProcesses() {
            for (const auto& p32 : processes) {
                std::wcout << p32.dwSize << " " << std::left << std::setw(5)
                           << p32.th32ProcessID << " " << std::setw(38)
                           << p32.szExeFile << " " << std::right << std::setw(5)
                           << p32.cntThreads << " " << std::setw(6)
                           << p32.th32ParentProcessID << "\n";
            }
        }
};

int main() {
    ProcessScanner scanner;
    scanner.updateProcesses();
    scanner.outputProcesses();
}
