// ERUltrawide.asi - ultrawide fix for ELDEN RING, applied in memory (game files stay untouched).
// Patches based on gurrgur/er-patcher and uberhalit/EldenRingFpsUnlockAndMore (both MIT):
//  1. Black bars: the JZ that applies 16:9 scaling becomes JMP
//  2. Resolution table: the 1920x1080 entry is replaced with the custom resolution (default: monitor)
//  3. Vignette off (it is sized for 16:9 and darkens the edges of wider screens)
//  4. Full-rate animations for characters outside the 16:9 area
#include <windows.h>
#include <stdio.h>
#include <string.h>

#define ERU_VERSION "1.0.0"

static char g_dir[MAX_PATH];
static FILE *g_log;

static void log_line(const char *fmt, ...)
{
    if (!g_log) return;
    SYSTEMTIME t; GetLocalTime(&t);
    fprintf(g_log, "%02d:%02d:%02d ", t.wHour, t.wMinute, t.wSecond);
    va_list a; va_start(a, fmt); vfprintf(g_log, fmt, a); va_end(a);
    fputc('\n', g_log); fflush(g_log);
}

// Hex pattern, "??" = any byte. Returns the single match in the game image, otherwise NULL.
static unsigned char *find_unique(const char *pattern, int *count)
{
    unsigned char bytes[128]; char wild[128]; int n = 0;
    for (const char *p = pattern; *p && n < 128; ) {
        while (*p == ' ') p++;
        if (!*p) break;
        if (p[0] == '?') { wild[n] = 1; bytes[n++] = 0; p += (p[1] == '?') ? 2 : 1; }
        else { wild[n] = 0; bytes[n++] = (unsigned char)strtoul((char[]){p[0], p[1], 0}, NULL, 16); p += 2; }
    }
    unsigned char *base = (unsigned char *)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    unsigned char *end = base + nt->OptionalHeader.SizeOfImage;
    unsigned char *found = NULL; *count = 0;
    MEMORY_BASIC_INFORMATION mbi;
    for (unsigned char *r = base; r < end && VirtualQuery(r, &mbi, sizeof mbi); r = (unsigned char *)mbi.BaseAddress + mbi.RegionSize) {
        if (mbi.State != MEM_COMMIT || (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))) continue;
        unsigned char *s = (unsigned char *)mbi.BaseAddress, *e = s + mbi.RegionSize - n;
        if (e > end - n) e = end - n;
        for (unsigned char *q = s; q <= e; q++) {
            if (*q != bytes[0]) continue;
            int j = 1;
            while (j < n && (wild[j] || q[j] == bytes[j])) j++;
            if (j == n) { found = q; (*count)++; }
        }
    }
    return *count == 1 ? found : NULL;
}

static BOOL write_mem(unsigned char *at, const void *data, size_t len)
{
    DWORD old;
    if (!VirtualProtect(at, len, PAGE_EXECUTE_READWRITE, &old)) return FALSE;
    memcpy(at, data, len);
    VirtualProtect(at, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), at, len);
    return TRUE;
}

static BOOL patch(const char *name, const char *pattern, int offset, const unsigned char *orig, const unsigned char *repl, size_t len)
{
    int count;
    unsigned char *at = find_unique(pattern, &count);
    if (!at) { log_line("%s: pattern found %d times (expected 1) - skipped", name, count); return FALSE; }
    at += offset;
    if (memcmp(at, orig, len) != 0) { log_line("%s: unexpected bytes - skipped", name); return FALSE; }
    BOOL ok = write_mem(at, repl, len);
    log_line("%s: %s (exe+0x%llX)", name, ok ? "applied" : "VirtualProtect failed",
             (unsigned long long)(at - (unsigned char *)GetModuleHandleA(NULL)));
    return ok;
}

// The game only offers resolutions from a built-in 16:9 table of <int width, int height> pairs
// (800x450 ... 3840x2160, 12 entries). The custom resolution replaces the 16:9 entry with the same height
// (3440x1440 -> 2560x1440, 2560x1080 -> 1920x1080, 5120x1440 -> 2560x1440), so it shows up where
// players expect it; without a same-height entry it replaces 1920x1080.
static void patch_resolution_table(int w, int h)
{
    int count;
    unsigned char *sig = find_unique("80 07 00 00 38 04 00 00 00 08 00 00 80 04 00 00", &count);
    if (!sig) { log_line("Resolution table: pattern found %d times (expected 1) - skipped", count); return; }
    int *table = (int *)sig - 7 * 2;   // 1920x1080 is the 8th entry
    const int entries = 12;
    if (table[0] != 800 || table[1] != 450 || table[(entries - 1) * 2] != 3840 || table[(entries - 1) * 2 + 1] != 2160) {
        log_line("Resolution table: unexpected layout - skipped");
        return;
    }
    int slot = 7;
    for (int i = 0; i < entries; i++)
        if (table[i * 2 + 1] == h) { slot = i; break; }
    int old_w = table[slot * 2], old_h = table[slot * 2 + 1];
    int res_new[2] = { w, h };
    BOOL ok = write_mem((unsigned char *)&table[slot * 2], res_new, sizeof res_new);
    log_line("Resolution table: %dx%d -> %dx%d %s", old_w, old_h, w, h, ok ? "applied" : "VirtualProtect failed");
}

static int ini_int(const char *key, int def)
{
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%s\\ERUltrawide.ini", g_dir);
    return GetPrivateProfileIntA("ERUltrawide", key, def, path);
}

static void run(void)
{
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%s\\ERUltrawide.log", g_dir);
    g_log = fopen(path, "w");
    log_line("ERUltrawide " ERU_VERSION " started");

    int w = ini_int("Width", 0), h = ini_int("Height", 0);
    if (w <= 0 || h <= 0) {
        DEVMODEA dm = { .dmSize = sizeof dm };
        if (EnumDisplaySettingsA(NULL, ENUM_CURRENT_SETTINGS, &dm)) { w = dm.dmPelsWidth; h = dm.dmPelsHeight; }
    }
    log_line("Target resolution %dx%d", w, h);

    // On 16:9 (or narrower) screens the game already fills the screen; leave it alone.
    if (w <= 0 || h <= 0 || (double)w / h <= 16.0 / 9.0 * 1.01) {
        log_line("Screen is not wider than 16:9 - nothing to do");
        log_line("done");
        fclose(g_log); g_log = NULL;
        return;
    }

    static const unsigned char jz[] = { 0x74 }, jmp[] = { 0xEB };
    patch("Black bars", "74 4F 45 8B 94 CC", 0, jz, jmp, 1);

    patch_resolution_table(w, h);

    if (ini_int("DisableVignette", 1)) {
        static const unsigned char o[] = { 0xF3, 0x45, 0x0F, 0x59, 0xC2 }, r[] = { 0xF3, 0x0F, 0x5C, 0xC0, 0x90 };
        patch("Vignette", "F3 0F 10 ?? ?? F3 0F 59 ?? ?? ?? ?? ?? E8 ?? ?? ?? ?? F3 41 0F ?? ?? F3 45 0F ?? ?? 4C 8D ?? ?? ?? ?? ?? ?? 48", 23, o, r, 5);
    }
    if (ini_int("FullRateAnimations", 1)) {
        static const unsigned char o[] = { 0xF3, 0x41, 0x0F, 0x5E, 0x4C, 0x24, 0x54 }, r[] = { 0x0F, 0x57, 0xC9, 0x66, 0x0F, 0xEF, 0xC9 };
        patch("Animation distance", "E8 ?? ?? ?? ?? 0F 28 ?? 0F 28 ?? E8 ?? ?? ?? ?? F3 0F ?? ?? 0F 28 ?? F3 41 0F 5E 4C 24 54", 23, o, r, 7);
    }
    log_line("done");
    fclose(g_log); g_log = NULL;
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(inst);
        GetModuleFileNameA(inst, g_dir, sizeof g_dir);
        char *slash = strrchr(g_dir, '\\');
        if (slash) *slash = 0;
        // Synchronous so the resolution table is patched before the game reads it.
        run();
    }
    return TRUE;
}
