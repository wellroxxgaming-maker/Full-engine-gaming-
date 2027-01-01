#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <jni.h>
#include "engine_core.hpp"

namespace {
wellroxx::engine::WellRoxxCore gCore;
}

extern "C" JNIEXPORT void JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_initEngine(
    JNIEnv* env, jclass, jobject assetManager, jlong availRamBytes, jint shaderProfile
) {
    AAssetManager* mgr = AAssetManager_fromJava(env, assetManager);
    if (mgr) {
        AAsset* m = AAssetManager_open(mgr, "chunks/manifest.json", AASSET_MODE_BUFFER);
        if (m) AAsset_close(m);
    }
    gCore.setShaderProfile(static_cast<wellroxx::engine::ShaderProfile>(shaderProfile), static_cast<uint64_t>(availRamBytes));
    gCore.streamChunks(0, 0, 1);
}

extern "C" JNIEXPORT jint JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_touchCabin(JNIEnv*, jclass, jfloat u, jfloat v) {
    return gCore.touchCabinHotspot(u, v);
}

extern "C" JNIEXPORT jfloat JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_stepSim(
    JNIEnv*, jclass, jfloat dt, jfloat steer, jfloat throttle, jfloat brake, jint gear
) {
    gCore.stepPhysics(dt, steer, throttle, brake, gear);
    return gCore.truck().speedKmh;
}

extern "C" JNIEXPORT jfloat JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_enginePitchFactor(JNIEnv*, jclass) {
    return gCore.truck().enginePitchFactor;
}

extern "C" JNIEXPORT void JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_triggerAudioCue(JNIEnv*, jclass, jint cueId) {
    gCore.triggerCue(static_cast<wellroxx::engine::AudioCueId>(cueId));
}

extern "C" JNIEXPORT void JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_applyAsset(
    JNIEnv* env, jclass, jstring id, jstring svg, jstring texPath, jfloat hue, jint stage, jstring lang
) {
    const char* cId = env->GetStringUTFChars(id, nullptr);
    const char* cSvg = env->GetStringUTFChars(svg, nullptr);
    const char* cTex = env->GetStringUTFChars(texPath, nullptr);
    const char* cLang = env->GetStringUTFChars(lang, nullptr);

    gCore.setStage(stage);
    gCore.setLanguage(cLang ? cLang : "ml");
    gCore.stitchAndAssignMaterial(cId ? cId : "slot", cSvg ? cSvg : "", cTex ? cTex : "", hue);

    env->ReleaseStringUTFChars(id, cId);
    env->ReleaseStringUTFChars(svg, cSvg);
    env->ReleaseStringUTFChars(texPath, cTex);
    env->ReleaseStringUTFChars(lang, cLang);
}
