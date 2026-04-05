#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspnet.h>
#include <pspnet_inet.h>
#include <pspnet_apctl.h>

PSP_MODULE_INFO("HelloPSP", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int done = 0;

int exit_callback(int arg1, int arg2, void *common) {
    done = 1;
    return 0;
}

int callback_thread(SceSize args, void *argp) {
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}

int setup_callbacks(void) {
    int thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
    if(thid >= 0) sceKernelStartThread(thid, 0, 0);
    return thid;
}

int main() {
    sceNetInit(0x20000, 0x20, 0x1000, 0x20, 0x1000);
    sceNetApctlInit(0x2000, 0x20);
    pspDebugScreenInit();
    setup_callbacks();

    pspDebugScreenPrintf("PSP Telegram Client\n");
    pspDebugScreenPrintf("===================\n");
    pspDebugScreenPrintf("Ready to work!\n");
    pspDebugScreenPrintf("Press X to exit\n");

    SceCtrlData pad;
    while(!done) {
        sceCtrlReadBufferPositive(&pad, 1);
        if(pad.Buttons & PSP_CTRL_CROSS) break;
        sceKernelDelayThread(100000);
    }

    sceKernelExitGame();
    return 0;
}
