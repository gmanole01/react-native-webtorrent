#include <jni.h>
#include "NitroUtpOnLoad.hpp"

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void*) {
  return margelo::nitro::nitroutp::initialize(vm);
}
