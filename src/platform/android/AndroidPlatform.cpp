#include "AndroidPlatform.h"

#ifdef FORGE_PLATFORM_ANDROID

#include "core/Logger.h"
#include <android/native_activity.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <jni.h>
#include <stdlib.h>

namespace forge {
namespace Platform {

static ANativeActivity* s_Activity = nullptr;
static AAssetManager* s_AssetManager = nullptr;

void Init(ANativeActivity* activity) {
    s_Activity = activity;
    s_AssetManager = activity->assetManager;
    
    FORGE_LOG_INFO("Android platform initialized");
    FORGE_LOG_INFO("Internal data path: " + GetInternalDataPath());
    FORGE_LOG_INFO("External data path: " + GetExternalDataPath());
}

void Shutdown() {
    s_Activity = nullptr;
    s_AssetManager = nullptr;
    
    FORGE_LOG_INFO("Android platform shutdown");
}

std::string GetInternalDataPath() {
    if (s_Activity) {
        return std::string(s_Activity->internalDataPath);
    }
    return "";
}

std::string GetExternalDataPath() {
    if (s_Activity) {
        return std::string(s_Activity->externalDataPath);
    }
    return "";
}

std::string GetObbPath() {
    if (s_Activity) {
        return std::string(s_Activity->obbPath);
    }
    return "";
}

std::string LoadAsset(const std::string& path) {
    if (!s_AssetManager) {
        return "";
    }
    
    AAsset* asset = AAssetManager_open(s_AssetManager, path.c_str(), AASSET_MODE_STREAMING);
    if (!asset) {
        FORGE_LOG_WARN("Failed to load asset: " + path);
        return "";
    }
    
    off_t size = AAsset_getLength(asset);
    std::string buffer(size, '\0');
    AAsset_read(asset, &buffer[0], size);
    
    AAsset_close(asset);
    
    return buffer;
}

bool AssetExists(const std::string& path) {
    if (!s_AssetManager) {
        return false;
    }
    
    AAsset* asset = AAssetManager_open(s_AssetManager, path.c_str(), AASSET_MODE_STREAMING);
    if (asset) {
        AAsset_close(asset);
        return true;
    }
    
    return false;
}

float GetDPI() {
    if (s_Activity) {
        JNIEnv* env = s_Activity->env;
        jclass native_activity_class = env->GetObjectClass(s_Activity->clazz);
        jmethodID get_resources_method = env->GetMethodID(
            native_activity_class,
            "getResources",
            "()Landroid/content/res/Resources;"
        );
        jobject resources = env->CallObjectMethod(s_Activity->clazz, get_resources_method);
        
        jclass resources_class = env->GetObjectClass(resources);
        jmethodID get_display_metrics_method = env->GetMethodID(
            resources_class,
            "getDisplayMetrics",
            "()Landroid/util/DisplayMetrics;"
        );
        jobject display_metrics = env->CallObjectMethod(resources, get_display_metrics_method);
        
        jclass display_metrics_class = env->GetObjectClass(display_metrics);
        jfieldID density_field = env->GetFieldID(display_metrics_class, "density", "F");
        float density = env->GetFloatField(display_metrics, density_field);
        
        return density * 160.0f;  // Convert density to DPI
    }
    
    return 160.0f;  // Default DPI
}

Vector2 GetScreenSize() {
    Vector2 size = { 0, 0 };
    
    if (s_Activity) {
        JNIEnv* env = s_Activity->env;
        jclass native_activity_class = env->GetObjectClass(s_Activity->clazz);
        jmethodID get_resources_method = env->GetMethodID(
            native_activity_class,
            "getResources",
            "()Landroid/content/res/Resources;"
        );
        jobject resources = env->CallObjectMethod(s_Activity->clazz, get_resources_method);
        
        jclass resources_class = env->GetObjectClass(resources);
        jmethodID get_display_metrics_method = env->GetMethodID(
            resources_class,
            "getDisplayMetrics",
            "()Landroid/util/DisplayMetrics;"
        );
        jobject display_metrics = env->CallObjectMethod(resources, get_display_metrics_method);
        
        jclass display_metrics_class = env->GetObjectClass(display_metrics);
        jfieldID width_field = env->GetFieldID(display_metrics_class, "widthPixels", "I");
        jfieldID height_field = env->GetFieldID(display_metrics_class, "heightPixels", "I");
        
        size.x = static_cast<float>(env->GetIntField(display_metrics, width_field));
        size.y = static_cast<float>(env->GetIntField(display_metrics, height_field));
    }
    
    return size;
}

void ShowToast(const std::string& message) {
    if (!s_Activity) {
        return;
    }
    
    JNIEnv* env = s_Activity->env;
    
    // Get Activity class
    jclass activity_class = env->GetObjectClass(s_Activity->clazz);
    
    // Get getApplicationContext method
    jmethodID get_application_context = env->GetMethodID(
        activity_class,
        "getApplicationContext",
        "()Landroid/content/Context;"
    );
    
    jobject context = env->CallObjectMethod(s_Activity->clazz, get_application_context);
    
    // Get Toast class
    jclass toast_class = env->FindClass("android/widget/Toast");
    
    // Get makeText method
    jmethodID make_text = env->GetStaticMethodID(
        toast_class,
        "makeText",
        "(Landroid/content/Context;Ljava/lang/CharSequence;I)Landroid/widget/Toast;"
    );
    
    // Create Java string
    jstring message_string = env->NewStringUTF(message.c_str());
    
    // Create toast
    jobject toast = env->CallStaticObjectMethod(
        toast_class,
        make_text,
        context,
        message_string,
        1  // Toast.LENGTH_SHORT
    );
    
    // Show toast
    jmethodID show_method = env->GetMethodID(toast_class, "show", "()V");
    env->CallVoidMethod(toast, show_method);
}

} // namespace Platform
} // namespace forge

#endif // FORGE_PLATFORM_ANDROID
