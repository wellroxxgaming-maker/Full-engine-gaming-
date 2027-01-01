#include <jni.h>
#include <string>
#include "chunk_manifest_reader.hpp"
#include "fx_bridge_core.hpp"
#include "material_preset_store.hpp"

namespace {
wellroxx::engine::WellRoxxFxSession gFxSession;
wellroxx::chunks::ChunkManifestIndex gChunkIndex;
}

extern "C" JNIEXPORT void JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_configureFxSession(
    JNIEnv* env, jclass, jlong availRamBytes, jint shaderProfile, jstring lang
) {
    const char* cLang = env->GetStringUTFChars(lang, nullptr);
    gFxSession.configureSession(
        static_cast<uint64_t>(availRamBytes),
        shaderProfile,
        cLang ? cLang : "ml"
    );
    env->ReleaseStringUTFChars(lang, cLang);
}

extern "C" JNIEXPORT void JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_updateFxTuning(
    JNIEnv*, jclass, jfloat haze, jfloat waterRefl, jfloat glassIor, jfloat temp, jboolean pathTrace
) {
    gFxSession.updateFxTuning(haze, waterRefl, glassIor, temp, pathTrace == JNI_TRUE);
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_saveMaterialPreset(
    JNIEnv* env, jclass, jstring filePath, jstring name, jfloat clearcoat, jfloat exposure
) {
    const char* cPath = env->GetStringUTFChars(filePath, nullptr);
    const char* cName = env->GetStringUTFChars(name, nullptr);

    wellroxx::presets::MaterialPreset preset;
    preset.name = cName ? cName : "wellroxx_preset";
    preset.clearcoat = clearcoat;
    preset.exposure = exposure;
    bool ok = wellroxx::presets::MaterialPresetStore::savePreset(cPath ? cPath : "", preset);

    env->ReleaseStringUTFChars(filePath, cPath);
    env->ReleaseStringUTFChars(name, cName);
    return ok ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jint JNICALL
Java_com_wellroxx_engine_NativeEngineBridge_loadedChunkIndexCount(JNIEnv*, jclass) {
    return static_cast<jint>(gChunkIndex.count());
}
