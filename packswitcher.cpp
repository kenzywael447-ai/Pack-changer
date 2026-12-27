// PackSwitcher - stage 1: probe the pack functions (MCPE 26.71, arm64)
// build-id of the analyzed libminecraftpe.so: fe42af0577971740c92ff18cd32978ef4287d824
// Needs Dobby (dobby.h + libdobby.a for arm64-v8a)
#include <jni.h>
#include <link.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>
#include <thread>
#include <android/log.h>
#include "dobby.h"

#define LOG_PATH "/sdcard/Android/data/com.mojang.minecraftpe/files/packswitcher.log"
#define LOG(...) do { \
    __android_log_print(ANDROID_LOG_INFO, "PackSwitcher", __VA_ARGS__); \
    if (FILE* f = fopen(LOG_PATH, "a")) { fprintf(f, __VA_ARGS__); fputc('\n', f); fclose(f); } \
} while (0)

struct Probe { uintptr_t rva; const char* name; };
static const Probe kProbes[] = {
    {0x933f598,  "ResourcePackManager::getPackStackIndexOfResource"},
    {0x11b36e4c, "RefreshQueue::reloadUserPacks (lambda)"},
    {0x11b36a70, "RefreshQueue::refreshPacks (lambda)"},
    {0xc746e3c,  "RepositoryLoading::reloadUserPacks"},
};

static uintptr_t gBase = 0;

// Runs before the hooked function; all registers are preserved
static void onCall(void* address, DobbyRegisterContext* ctx) {
    static int count[sizeof(kProbes) / sizeof(kProbes[0])] = {};
    uintptr_t rva = (uintptr_t)address - gBase;
    for (size_t i = 0; i < sizeof(kProbes) / sizeof(kProbes[0]); i++) {
        if (kProbes[i].rva == rva && count[i]++ < 10) {
            LOG("%s x0=%llx x1=%llx x8=%llx", kProbes[i].name,
                (unsigned long long)ctx->general.regs.x0,
                (unsigned long long)ctx->general.regs.x1,
                (unsigned long long)ctx->general.regs.x8);
        }
    }
}

static int findGame(dl_phdr_info* info, size_t, void*) {
    if (info->dlpi_name && strstr(info->dlpi_name, "libminecraftpe.so")) {
        gBase = info->dlpi_addr;
        return 1;
    }
    return 0;
}

static void install() {
    while (!dl_iterate_phdr(findGame, nullptr)) usleep(1000);
    LOG("base=%llx", (unsigned long long)gBase);
    for (const Probe& p : kProbes) {
        int r = DobbyInstrument((void*)(gBase + p.rva), onCall);
        LOG("probe %s -> %d", p.name, r);
    }
}

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM*, void*) {
    std::thread(install).detach();
    return JNI_VERSION_1_6;
}
