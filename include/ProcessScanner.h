#pragma once

#include <windows.h>
#include <tlhelp32.h>
#include <vector>
#include <string>

class ProcessScanner {
    private:
        std::vector<PROCESSENTRY32> processes;

    public:
        void updateProcesses();
        const std::vector<PROCESSENTRY32>& getProcesses();
        void outputProcesses();
};

class ProcessManager {
    private:
        ProcessScanner scanner;

    public:
        bool processTermination(DWORD PID, DWORD&errorCode);
        bool processRestart(DWORD PID, DWORD& errorCode);

};
