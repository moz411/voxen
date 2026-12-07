val voxenStereoKit = providers.gradleProperty("voxenStereoKit").orNull?.toBoolean() ?: false

plugins { id("com.android.application") }

val voxenVision = providers.gradleProperty("voxenVision").orNull?.toBoolean() ?: !voxenStereoKit
val openCvDir = providers.gradleProperty("openCvDir").orNull

android {
    namespace = "org.voxen.xr"
    compileSdk = 35

    defaultConfig {
        applicationId = "org.voxen.xr"
        minSdk = 29
        targetSdk = 35
        versionCode = 1
        versionName = "0.1.0"
        buildConfigField("boolean", "VOXEN_WITH_VISION", voxenVision.toString())

        externalNativeBuild {
            cmake {
                cppFlags += "-std=c++20"
                arguments += "-DANDROID_STL=c++_shared"
                arguments += "-DVOXEN_WITH_VISION=${if (voxenVision) "ON" else "OFF"}"
                if (openCvDir != null) arguments += "-DOpenCV_DIR=$openCvDir"
                arguments += "-DVOXEN_USE_STEREOKIT=${if (voxenStereoKit) "ON" else "OFF"}"
            }
        }
        ndk { abiFilters += "arm64-v8a" }
    }

    sourceSets.getByName("main").manifest.srcFile(
        if (voxenStereoKit) "src/stereokit/AndroidManifest.xml" else "src/main/AndroidManifest.xml"
    )

    buildFeatures {
        prefab = true
        buildConfig = true
    }

    externalNativeBuild {
        cmake {
            path = file("../../CMakeLists.txt")
            version = "3.22.1"
        }
    }
}

dependencies {
    implementation("org.khronos.openxr:openxr_loader_for_android:1.1.63")
}
