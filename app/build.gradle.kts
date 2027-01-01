plugins {
    id("com.android.application")
    id("org.jetbrains.kotlin.android")
}

android {
    namespace = "com.wellroxx.engine"
    compileSdk = 35

    defaultConfig {
        applicationId = "com.wellroxx.engine"
        minSdk = 26
        targetSdk = 35
        versionCode = 1
        versionName = "0.9-beta-wellroxx"

        externalNativeBuild {
            cmake {
                cppFlags += listOf("-std=c++17", "-O3", "-ffast-math")
                arguments += listOf("-DANDROID_STL=c++_shared")
            }
        }
        ndk {
            abiFilters += listOf("arm64-v8a")
        }
    }

    flavorDimensions += "shaderTier"
    productFlavors {
        create("universal") {
            dimension = "shaderTier"
            resValue("string", "app_name_variant", "WellRoxx Engine (Universal)")
        }
        create("elite") {
            dimension = "shaderTier"
            resValue("string", "app_name_variant", "WellRoxx Engine (Elite)")
        }
    }

    externalNativeBuild {
        cmake {
            path = file("src/main/cpp/CMakeLists.txt")
            version = "3.22.1"
        }
    }

    androidResources {
        noCompress += listOf("bin", "pak", "pbr", "spv", "dat", "part000")
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }
    kotlinOptions {
        jvmTarget = "17"
    }
}

dependencies {
    implementation("androidx.core:core-ktx:1.13.1")
    implementation("androidx.appcompat:appcompat:1.7.0")
    implementation("androidx.constraintlayout:constraintlayout:2.1.4")
    implementation("androidx.lifecycle:lifecycle-runtime-ktx:2.8.6")
}
