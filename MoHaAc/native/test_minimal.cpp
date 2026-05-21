#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

// Test: Can we compile basic Windows API code with km/crt only?

int WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    if (fdwReason == DLL_PROCESS_ATTACH) {
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap != INVALID_HANDLE_VALUE) CloseHandle(snap);
    }
    return TRUE;
}

__declspec(dllexport) const char* GetVersion() {
    return "MoHa v6.1 Test";
}
