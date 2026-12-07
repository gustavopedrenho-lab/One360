// ONE360 Milestone 001: native 720p boot/display foundation.
// Tile rendering and full dashboard navigation are planned for later milestones.

#include <stdbool.h>
#include <stdint.h>

#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/splash.h"

enum {
    ONE360_SPLASH_MS = 1200,
    ONE360_BUFFERS = 2,
    ONE360_SWAP_INTERVAL = 1,
    ONE360_BEGIN_TIMEOUT_MS = 5000,
    ONE360_BACKGROUND_ARGB = 0xFF101414,
};

static void one360_run(uint32_t width, uint32_t height)
{
    xsdk_log_write("ONE360: display ready at %ux%u", (unsigned)width, (unsigned)height);
    xsdk_log_write("ONE360: milestone 001 background loop; Back exits");

    for (;;) {
        INPUT_STATE input = {0};

        if (XamInputGetState(0, 0, &input) == ERROR_SUCCESS &&
            (input.gamepad.buttons & INPUT_GAMEPAD_BACK)) {
            xsdk_log_write("ONE360: Back pressed; returning to launcher");
            return;
        }

        uint32_t address = 0;
        const NTSTATUS status = xsdk_present_begin(&address, ONE360_BEGIN_TIMEOUT_MS);
        if (!NT_SUCCESS(status)) {
            xsdk_log_write("ONE360: xsdk_present_begin failed: 0x%08X", (unsigned)status);
            return;
        }

        // Metro-dark background. The tile UI arrives in milestone 002.
        xsdk_gpu_resolve(address, width, height, ONE360_BACKGROUND_ARGB);
        xsdk_present_end();
    }
}

int main(void)
{
    xsdk_log_write("ONE360: starting milestone 001");

    const NTSTATUS splash_status = xsdk_splash_show(ONE360_SPLASH_MS);
    if (!NT_SUCCESS(splash_status)) {
        xsdk_log_write("ONE360: splash unavailable: 0x%08X", (unsigned)splash_status);
    }

    NTSTATUS status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("ONE360: xsdk_gpu_open failed: 0x%08X", (unsigned)status);
        return 1;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, ONE360_BUFFERS,
                               ONE360_SWAP_INTERVAL, &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("ONE360: xsdk_present_open failed: 0x%08X", (unsigned)status);
        (void)xsdk_gpu_close();
        return 1;
    }

    one360_run(width, height);

    xsdk_present_close();
    status = xsdk_gpu_close();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("ONE360: xsdk_gpu_close failed: 0x%08X", (unsigned)status);
    }

    xsdk_log_write("ONE360: finished");
    return 0;
}
