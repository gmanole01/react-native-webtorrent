#ifndef _LOG_H
#define _LOG_H

#define UM_TAG "UdpManager"

#ifdef __ANDROID__
#include <android/log.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, UM_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, UM_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, UM_TAG, __VA_ARGS__)
#else
#include <cstdio>
#define LOGI(...)                                                              \
  printf("[" UM_TAG "] " __VA_ARGS__);                                         \
  printf("\n")
#define LOGW(...)                                                              \
  printf("[" UM_TAG "] WARN: " __VA_ARGS__);                                   \
  printf("\n")
#define LOGE(...)                                                              \
  printf("[" UM_TAG "] ERROR: " __VA_ARGS__);                                  \
  printf("\n")
#endif

#endif // _LOG_H