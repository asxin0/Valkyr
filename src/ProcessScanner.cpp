#include "ProcessScanner.h"

#include <windows.h>
#include <TlHelp32.h>
#include <iomanip>
#include <iostream>
#include <vector>

void ProcessScanner::updateProcesses() {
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
    CloseHandle(snap);
}

const std::vector<PROCESSENTRY32>& ProcessScanner::getProcesses() {
    updateProcesses();
    return processes;
}

void ProcessScanner::outputProcesses() {
    for (const auto& p32 : processes) {
        std::wcout << p32.dwSize << " " << std::left << std::setw(5)
                   << p32.th32ProcessID << " " << std::setw(38)
                   << p32.szExeFile << " " << std::right << std::setw(5)
                   << p32.cntThreads << " " << std::setw(6)
                   << p32.th32ParentProcessID << "\n";
    }
}

bool ProcessManager::processTermination(DWORD PID, DWORD&errorCode) {
    HANDLE process = OpenProcess(PROCESS_TERMINATE, false, PID);

    if (!process) {
        errorCode = GetLastError();
        CloseHandle(process);
        return false;
    }

    if (!TerminateProcess(process, 0)) {
        errorCode = GetLastError();
        CloseHandle(process);
        return false;
    }

    CloseHandle(process);
    return true;
}

bool ProcessManager::processRestart(DWORD PID, DWORD& errorCode) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, true, PID);
    if (process == NULL)
    {
    std::cout << "open failed\n";
    errorCode = GetLastError();
    return false;
    }

    wchar_t buffer[MAX_PATH];
    DWORD size = MAX_PATH;

    if (!QueryFullProcessImageNameW(process, 0, buffer, &size)) {
        std::cout << "query";
        errorCode = GetLastError();
        CloseHandle(process);
        return false;
    }

    CloseHandle(process);

    if (processTermination(PID, errorCode) == false) {
        std::cout << "term";
        errorCode = GetLastError();
        return false;
    }

    STARTUPINFOW si{};
    PROCESS_INFORMATION pi{};

    si.cb = sizeof(si);

    BOOL success = CreateProcessW(
        buffer,
        NULL,
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &si,
        &pi
    );

    if (success == false) {
        std::cout << "creation";
        errorCode = GetLastError();

        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);

        return false;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return true;
}
