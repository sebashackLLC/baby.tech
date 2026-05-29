#include <Windows.h>
#include <Psapi.h>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#pragma comment(lib, "Psapi.lib")

// ============================================================================
// Signature Scanner
// ============================================================================

namespace Scanner
{
    struct PatternByte
    {
        uint8_t value;
        bool isWildcard;
    };

    std::vector<PatternByte> ParsePattern(const char* pattern)
    {
        std::vector<PatternByte> bytes;
        const char* cur = pattern;

        while (*cur)
        {
            if (*cur == ' ') { cur++; continue; }

            if (*cur == '?')
            {
                bytes.push_back({ 0, true });
                cur++;
                if (*cur == '?') cur++;
                continue;
            }

            PatternByte pb;
            pb.isWildcard = false;
            pb.value = static_cast<uint8_t>(strtoul(cur, nullptr, 16));
            bytes.push_back(pb);
            cur += 2;
        }

        return bytes;
    }

    uintptr_t FindPattern(uintptr_t baseAddr, size_t regionSize, const char* pattern)
    {
        auto patternBytes = ParsePattern(pattern);
        size_t patternLen = patternBytes.size();

        if (patternLen == 0 || regionSize < patternLen)
            return 0;

        for (size_t i = 0; i <= regionSize - patternLen; i++)
        {
            bool found = true;
            for (size_t j = 0; j < patternLen; j++)
            {
                if (!patternBytes[j].isWildcard)
                {
                    uint8_t byte = *reinterpret_cast<uint8_t*>(baseAddr + i + j);
                    if (byte != patternBytes[j].value)
                    {
                        found = false;
                        break;
                    }
                }
            }

            if (found)
                return baseAddr + i;
        }

        return 0;
    }

    // Find ALL matches
    std::vector<uintptr_t> FindAllPatterns(uintptr_t baseAddr, size_t regionSize, const char* pattern)
    {
        std::vector<uintptr_t> results;
        auto patternBytes = ParsePattern(pattern);
        size_t patternLen = patternBytes.size();

        if (patternLen == 0 || regionSize < patternLen)
            return results;

        for (size_t i = 0; i <= regionSize - patternLen; i++)
        {
            bool found = true;
            for (size_t j = 0; j < patternLen; j++)
            {
                if (!patternBytes[j].isWildcard)
                {
                    uint8_t byte = *reinterpret_cast<uint8_t*>(baseAddr + i + j);
                    if (byte != patternBytes[j].value)
                    {
                        found = false;
                        break;
                    }
                }
            }

            if (found)
            {
                results.push_back(baseAddr + i);
                i += patternLen - 1; // skip past this match
            }
        }

        return results;
    }
}

// ============================================================================
// Module Helper
// ============================================================================

struct ModuleInfo
{
    uintptr_t base;
    size_t size;
};

bool GetModuleInfo(const char* moduleName, ModuleInfo& info)
{
    HMODULE hModule = GetModuleHandleA(moduleName);
    if (!hModule)
        return false;

    MODULEINFO mi = {};
    if (!GetModuleInformation(GetCurrentProcess(), hModule, &mi, sizeof(mi)))
        return false;

    info.base = reinterpret_cast<uintptr_t>(mi.lpBaseOfDll);
    info.size = mi.SizeOfImage;
    return true;
}

// ============================================================================
// Helper: check if address looks like a function start (common x64 prologues)
// ============================================================================

bool LooksLikeFunctionStart(uintptr_t addr)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(addr);

    // 48 89 xx 24 xx  - mov [rsp+xx], reg (very common prologue)
    if (p[0] == 0x48 && p[1] == 0x89 && p[3] == 0x24)
        return true;

    // 40 53 / 40 55 / 40 56 / 40 57 - push rbx/rbp/rsi/rdi
    if (p[0] == 0x40 && (p[1] == 0x53 || p[1] == 0x55 || p[1] == 0x56 || p[1] == 0x57))
        return true;

    // 48 83 EC xx - sub rsp, xx
    if (p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xEC)
        return true;

    // 48 81 EC xx xx xx xx - sub rsp, xxxxxxxx
    if (p[0] == 0x48 && p[1] == 0x81 && p[2] == 0xEC)
        return true;

    // 55 - push rbp
    if (p[0] == 0x55)
        return true;

    // 53 - push rbx  
    if (p[0] == 0x53)
        return true;

    // 4C 89 xx 24 - mov [rsp+xx], r8-r15
    if (p[0] == 0x4C && p[1] == 0x89 && p[3] == 0x24)
        return true;

    // 41 56 / 41 57 - push r14/r15
    if (p[0] == 0x41 && (p[1] == 0x56 || p[1] == 0x57 || p[1] == 0x54 || p[1] == 0x55))
        return true;

    return false;
}

// Check if the preceding byte(s) look like a function end (ret / int3 padding)
bool PrecededByFunctionEnd(uintptr_t addr)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(addr);

    // CC = int3 padding
    if (p[-1] == 0xCC)
        return true;

    // C3 = ret
    if (p[-1] == 0xC3)
        return true;

    // C2 xx xx = ret imm16
    if (p[-3] == 0xC2)
        return true;

    return false;
}

// ============================================================================
// Dump Logic  
// ============================================================================

FILE* g_dumpFile = nullptr;

void Print(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);

    if (g_dumpFile)
    {
        va_start(args, fmt);
        vfprintf(g_dumpFile, fmt, args);
        va_end(args);
    }
}

void PrintBytes(uintptr_t addr, int count)
{
    for (int b = 0; b < count; b++)
    {
        uint8_t byte = *reinterpret_cast<uint8_t*>(addr + b);
        Print("%02X ", byte);
    }
}

// Generate a signature string from bytes at address, using wildcards for
// bytes that look like relative offsets (bytes 4-7 after E8/E9 calls, etc.)
void GenerateSignature(uintptr_t addr, int len)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(addr);
    
    Print("    Suggested sig: \"");
    for (int i = 0; i < len; i++)
    {
        // Simple heuristic: wildcard bytes that are part of relative call/jmp offsets
        // or displacement values in mov/lea instructions
        bool wildcard = false;

        // Check if this byte is part of a 4-byte displacement after certain opcodes
        // E8 xx xx xx xx = call rel32
        // E9 xx xx xx xx = jmp rel32
        if (i >= 1 && i <= 4)
        {
            if (p[i - 1] == 0xE8 || p[i - 1] == 0xE9) wildcard = true;
        }
        if (i >= 2 && i <= 5)
        {
            if (p[i - 2] == 0xE8 || p[i - 2] == 0xE9) wildcard = true;
        }
        if (i >= 3 && i <= 6)
        {
            if (p[i - 3] == 0xE8 || p[i - 3] == 0xE9) wildcard = true;
        }
        if (i >= 4 && i <= 7)
        {
            if (p[i - 4] == 0xE8 || p[i - 4] == 0xE9) wildcard = true;
        }

        if (wildcard)
            Print("? ");
        else
            Print("%02X ", p[i]);
    }
    Print("\"\n");
}

void DumpSignatures()
{
    AllocConsole();
    SetConsoleTitleA("dumpertputinehrtebro - Signature Dumper v2");

    FILE* conOut = nullptr;
    freopen_s(&conOut, "CONOUT$", "w", stdout);
    freopen_s(&conOut, "CONOUT$", "w", stderr);

    // Dump file
    char dumpPath[MAX_PATH];
    GetModuleFileNameA(nullptr, dumpPath, MAX_PATH);
    std::string basePath(dumpPath);
    basePath = basePath.substr(0, basePath.find_last_of("\\/") + 1);
    basePath += "sig_dump_v2.txt";
    fopen_s(&g_dumpFile, basePath.c_str(), "w");

    Print("============================================================\n");
    Print("  dumpertputinehrtebro v2 - Smart Signature Dumper\n");
    Print("============================================================\n\n");

    ModuleInfo clientInfo = {};
    if (!GetModuleInfo("client.dll", clientInfo))
    {
        Print("[!] FATAL: client.dll not found!\n");
        system("pause");
        return;
    }

    Print("[*] client.dll base: 0x%p  size: 0x%zX\n\n", (void*)clientInfo.base, clientInfo.size);

    // ========================================================================
    // STEP 1: Find the known working sigs as anchors
    // ========================================================================
    Print("=== STEP 1: Finding anchor signatures ===\n\n");

    const char* onDataChangedSig = "40 55 53 41 57 48 8D 6C 24";
    const char* clientThinkSig = "48 89 5C 24 ? 48 89 6C 24 ? 56 57 41 56 48 83 EC ? 4C 89 7C 24";

    uintptr_t onDataChangedAddr = Scanner::FindPattern(clientInfo.base, clientInfo.size, onDataChangedSig);
    uintptr_t clientThinkAddr = Scanner::FindPattern(clientInfo.base, clientInfo.size, clientThinkSig);

    if (onDataChangedAddr)
        Print("[+] CTFDroppedWeapon_OnDataChanged:  0x%p (RVA: 0x%llX)\n", (void*)onDataChangedAddr, (unsigned long long)(onDataChangedAddr - clientInfo.base));
    else
        Print("[-] CTFDroppedWeapon_OnDataChanged:  NOT FOUND\n");

    if (clientThinkAddr)
        Print("[+] CTFDroppedWeapon_ClientThink:    0x%p (RVA: 0x%llX)\n", (void*)clientThinkAddr, (unsigned long long)(clientThinkAddr - clientInfo.base));
    else
        Print("[-] CTFDroppedWeapon_ClientThink:    NOT FOUND\n");

    // ========================================================================
    // STEP 2: Try the original sig + partial matches
    // ========================================================================
    Print("\n=== STEP 2: Trying original & partial patterns ===\n\n");

    const char* originalSig = "48 89 74 24 ? 57 48 81 EC ? ? ? ? 48 8B F2 48 8B F9 E8 ? ? ? ? 84 C0";

    // Partial patterns to try - shorter sub-sequences
    const char* partialSigs[] = {
        // Original full
        "48 89 74 24 ? 57 48 81 EC ? ? ? ? 48 8B F2 48 8B F9 E8 ? ? ? ? 84 C0",
        // First half
        "48 89 74 24 ? 57 48 81 EC ? ? ? ? 48 8B F2 48 8B F9",
        // Even shorter
        "48 89 74 24 ? 57 48 81 EC ? ? ? ? 48 8B F2",
        // Just the prologue
        "48 89 74 24 ? 57 48 81 EC",
        // Second half pattern - the key identifying part
        "48 8B F2 48 8B F9 E8 ? ? ? ? 84 C0",
        // Alternative prologue patterns for OnInternalDrawModel
        // Sometimes the compiler changes the stack frame or register saves
        "48 89 74 24 ? 48 89 7C 24 ? 48 81 EC",
        "48 89 74 24 ? 57 48 83 EC",
        "48 89 74 24 ? 41 56 48 81 EC",
        "48 89 74 24 ? 41 56 48 83 EC",
    };

    const char* partialNames[] = {
        "Full original",
        "First half (17 bytes)",
        "Shorter (15 bytes)",
        "Prologue only (9 bytes)",
        "Second half (13 bytes)",
        "Alt prologue 1",
        "Alt prologue 2",
        "Alt prologue 3",
        "Alt prologue 4",
    };

    for (int i = 0; i < sizeof(partialSigs) / sizeof(partialSigs[0]); i++)
    {
        auto results = Scanner::FindAllPatterns(clientInfo.base, clientInfo.size, partialSigs[i]);
        Print("[%s] %-30s -> %zu match(es)\n", results.empty() ? "-" : "+", partialNames[i], results.size());

        for (size_t r = 0; r < results.size() && r < 5; r++)
        {
            uintptr_t addr = results[r];
            Print("    [%zu] 0x%p (RVA: 0x%llX)\n", r, (void*)addr, (unsigned long long)(addr - clientInfo.base));
            Print("    Bytes: ");
            PrintBytes(addr, 48);
            Print("\n");
            GenerateSignature(addr, 32);
            Print("\n");
        }
    }

    // ========================================================================
    // STEP 3: Scan near anchor functions for function starts
    // ========================================================================
    Print("\n=== STEP 3: Scanning near anchor functions ===\n\n");

    uintptr_t anchorAddr = 0;
    if (onDataChangedAddr && clientThinkAddr)
        anchorAddr = (onDataChangedAddr < clientThinkAddr) ? clientThinkAddr : onDataChangedAddr;
    else if (onDataChangedAddr)
        anchorAddr = onDataChangedAddr;
    else if (clientThinkAddr)
        anchorAddr = clientThinkAddr;

    if (anchorAddr)
    {
        // OnInternalDrawModel is typically near the other CTFDroppedWeapon functions
        // Scan +/- 0x2000 bytes around the anchor
        uintptr_t scanStart = anchorAddr - 0x2000;
        uintptr_t scanEnd = anchorAddr + 0x2000;

        // Clamp to module bounds
        if (scanStart < clientInfo.base) scanStart = clientInfo.base;
        if (scanEnd > clientInfo.base + clientInfo.size) scanEnd = clientInfo.base + clientInfo.size;

        Print("[*] Scanning 0x%p - 0x%p for function starts...\n", (void*)scanStart, (void*)scanEnd);
        Print("[*] Anchor at 0x%p\n\n", (void*)anchorAddr);

        int funcCount = 0;
        for (uintptr_t addr = scanStart; addr < scanEnd; addr++)
        {
            if (LooksLikeFunctionStart(addr) && PrecededByFunctionEnd(addr))
            {
                uintptr_t rva = addr - clientInfo.base;
                
                // Mark known functions
                const char* label = "";
                if (addr == onDataChangedAddr) label = " <-- OnDataChanged";
                else if (addr == clientThinkAddr) label = " <-- ClientThink";

                Print("[F%03d] 0x%p (RVA: 0x%llX)%s\n", funcCount, (void*)addr, (unsigned long long)rva, label);
                Print("       Bytes: ");
                PrintBytes(addr, 48);
                Print("\n");
                GenerateSignature(addr, 28);
                Print("\n");

                funcCount++;
            }
        }

        Print("\n[*] Found %d function candidates near anchors\n", funcCount);
    }
    else
    {
        Print("[!] No anchor functions found, cannot do proximity scan\n");
    }

    // ========================================================================
    // Done
    // ========================================================================
    Print("\n============================================================\n");
    Print("  Dump complete. Results saved to:\n  %s\n", basePath.c_str());
    Print("  Press any key to unload...\n");
    Print("============================================================\n");

    if (g_dumpFile)
    {
        fclose(g_dumpFile);
        g_dumpFile = nullptr;
    }

    system("pause >nul");
    if (conOut)
        fclose(conOut);
    FreeConsole();
}

// ============================================================================
// DLL Entry Point
// ============================================================================

DWORD WINAPI MainThread(LPVOID lpParam)
{
    Sleep(3000);
    DumpSignatures();
    FreeLibraryAndExitThread(static_cast<HMODULE>(lpParam), 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, MainThread, hModule, 0, nullptr);
    }
    return TRUE;
}
