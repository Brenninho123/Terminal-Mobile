#include <jni.h>
#include <android/log.h>
#include <android_native_app_glue.h>

#define LOG_TAG "TerminalMobileNative"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

static void handle_app_cmd(struct android_app* app, int32_t cmd) {
    switch (cmd) {
        case APP_CMD_INIT_WINDOW:
            LOGI("Window initialized.");
            break;
        case APP_CMD_TERM_WINDOW:
            LOGI("Window terminated.");
            break;
        case APP_CMD_GAINED_FOCUS:
            LOGI("Application gained focus.");
            break;
        case APP_CMD_LOST_FOCUS:
            LOGI("Application lost focus.");
            break;
    }
}

void android_main(struct android_app* state) {
    LOGI("Terminal-Mobile started.");

    state->onAppCmd = handle_app_cmd;

    while (1) {
        int ident;
        int events;
        struct android_poll_source* source;

        while ((ident = ALooper_pollAll(0, NULL, &events, (void**)&source)) >= 0) {
            if (source != NULL) {
                source->process(state, source);
            }

            if (state->destroyRequested != 0) {
                LOGI("Terminating Terminal-Mobile.");
                return;
            }
        }
    }
}
