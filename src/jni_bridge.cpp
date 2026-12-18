#include <jni.h>
#include <android/log.h>
#include "api.h"

#define LOG_TAG "AuroraJNI"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

extern "C" {
    JNIEXPORT void JNICALL
    Java_com_antiban_freefire_Aurora_init(JNIEnv *env, jobject thiz) {
        LOGI("Initializing Aurora");
        aurora_init();
    }

    JNIEXPORT void JNICALL
    Java_com_antiban_freefire_Aurora_apply(JNIEnv *env, jobject thiz, jint profile) {
        LOGI("Applying profile %d", profile);
        aurora_apply(profile);
    }

    JNIEXPORT void JNICALL
    Java_com_antiban_freefire_Aurora_restore(JNIEnv *env, jobject thiz) {
        LOGI("Restoring original values");
        aurora_restore();
    }

    JNIEXPORT jint JNICALL
    Java_com_antiban_freefire_Aurora_status(JNIEnv *env, jobject thiz) {
        int status = aurora_status();
        LOGI("Status check: %d", status);
        return status;
    }
}