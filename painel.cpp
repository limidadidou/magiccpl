#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cpl.h>
#include <shellapi.h>
#include <cstdio>

static HMODULE g_hMod = nullptr;

static void LogDebug(const char* msg) {
    OutputDebugStringA(msg);
    FILE* f = nullptr;
    if (fopen_s(&f, "cpl_debug.log", "a") == 0 && f) {
        std::fprintf(f, "%s\n", msg);
        std::fclose(f);
    }
}

extern "C" LONG CALLBACK CPlApplet(HWND hwndCPl, UINT uMsg, LPARAM lParam1, LPARAM lParam2) {
    (void)lParam1;
    switch (uMsg) {
        case CPL_INIT:
            LogDebug("CPL_INIT");
            return TRUE;

        case CPL_GETCOUNT:
            LogDebug("CPL_GETCOUNT");
            return 1;

        case CPL_INQUIRE: {
            auto* info = reinterpret_cast<LPCPLINFO>(lParam2);
            if (!info) return 1;
            info->idIcon = 1;
            info->idName = 101;
            info->idInfo = 102;
            info->lData = 0;
            LogDebug("CPL_INQUIRE");
            return 0;
        }

        case CPL_DBLCLK: {
            LogDebug("CPL_DBLCLK");

            // Resolve a pasta onde está o .cpl para abrir o .exe em C# ao lado dele
            char dir[MAX_PATH] = {0};
            GetModuleFileNameA(g_hMod, dir, MAX_PATH);
            for (int i = lstrlenA(dir) - 1; i >= 0; --i) {
                if (dir[i] == '\\' || dir[i] == '/') {
                    dir[i] = '\0';
                    break;
                }
            }

            char exePath[MAX_PATH] = {0};
            wsprintfA(exePath, "%s\\PainelApp.exe", dir);

            HINSTANCE hInst = ShellExecuteA(
                hwndCPl,
                "open",
                exePath,
                nullptr,
                dir,
                SW_SHOWNORMAL
            );

            if (reinterpret_cast<INT_PTR>(hInst) <= 32) {
                // Fallback de diagnóstico caso o .exe ainda não exista
                MessageBoxA(
                    hwndCPl,
                    exePath,
                    "CPL ativo (EXE nao encontrado)",
                    MB_OK | MB_ICONINFORMATION
                );
            }
            return 0;
        }

        case CPL_STOP:
        case CPL_EXIT:
            LogDebug("CPL_STOP/EXIT");
            return 0;
    }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    (void)lpvReserved;
    if (fdwReason == DLL_PROCESS_ATTACH) {
        g_hMod = hinstDLL;
        DisableThreadLibraryCalls(hinstDLL);
    }
    return TRUE;
}
