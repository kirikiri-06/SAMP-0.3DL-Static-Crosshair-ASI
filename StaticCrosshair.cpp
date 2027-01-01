// StaticCrosshair.asi - port of StaticCrosshair.lua 1.0.0 by Musaigen
// Target: gta_sa.exe 1.0 US (SA-MP 0.3DL). Patches the game only, not samp.dll.
//
// Optional StaticCrosshair.ini next to the .asi:
//   [settings]
//   use_same_radius_for_all_weapons=0
#include <windows.h>
#include <cstdint>
#include <cstring>

namespace {

struct Patch {
    uintptr_t address;
    SIZE_T size;
    uint8_t original[3];
    uint8_t patched[3];
};

// jmp short 0x609D82 ; nop   (replaces fld dword ptr [eax+8])
const Patch kPerWeapon  = { 0x609D1D, 3, {0xD9, 0x40, 0x08}, {0xEB, 0x63, 0x90} };
// nop ; nop                  (replaces jp +8)
const Patch kSameRadius = { 0x609D80, 2, {0x7A, 0x08},       {0x90, 0x90}       };

const Patch* g_applied = nullptr;

// Writes `to` only if the memory currently holds `from`.
bool Swap(const Patch& p, const uint8_t* from, const uint8_t* to) {
    void* target = reinterpret_cast<void*>(p.address);
    DWORD oldProtect = 0;
    if (!VirtualProtect(target, p.size, PAGE_EXECUTE_READWRITE, &oldProtect))
        return false;

    const bool match = std::memcmp(target, from, p.size) == 0;
    if (match)
        std::memcpy(target, to, p.size);

    VirtualProtect(target, p.size, oldProtect, &oldProtect);
    if (match)
        FlushInstructionCache(GetCurrentProcess(), target, p.size);
    return match;
}

bool UseSameRadius(HMODULE module) {
    char path[MAX_PATH] = {};
    const DWORD len = GetModuleFileNameA(module, path, MAX_PATH);
    if (len == 0 || len >= MAX_PATH)
        return false;

    char* dot = std::strrchr(path, '.');
    if (!dot || dot + 4 >= path + MAX_PATH)
        return false;
    std::strcpy(dot, ".ini");

    return GetPrivateProfileIntA("settings", "use_same_radius_for_all_weapons", 0, path) != 0;
}

} // namespace

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        const Patch& p = UseSameRadius(instance) ? kSameRadius : kPerWeapon;
        if (Swap(p, p.original, p.patched))
            g_applied = &p;
    } else if (reason == DLL_PROCESS_DETACH && reserved == nullptr && g_applied) {
        // Explicit unload (not process exit): put the original bytes back.
        Swap(*g_applied, g_applied->patched, g_applied->original);
        g_applied = nullptr;
    }
    return TRUE;
}
