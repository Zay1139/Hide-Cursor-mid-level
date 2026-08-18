#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>

using namespace geode::prelude;

#ifdef GEODE_IS_ANDROID
#include <jni.h>
#include <platform/android/jni/JniHelper.h>
#endif

class $modify(PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;
        
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("hide-cursor")) {
            hideCursor();
        }
        
        return true;
    }
    
    void hideCursor() {
        #ifdef GEODE_IS_ANDROID
        JNIEnv* env = JniHelper::getEnv();
        if (env) {
            jclass activityClass = env->FindClass("org/cocos2dx/lib/Cocos2dxActivity");
            if (activityClass) {
                jmethodID getWindowMethod = env->GetStaticMethodID(activityClass, "getWindow", "()Landroid/view/Window;");
                if (getWindowMethod) {
                    jobject window = env->CallStaticObjectMethod(activityClass, getWindowMethod);
                    if (window) {
                        jclass windowClass = env->GetObjectClass(window);
                        jmethodID setPointerIconMethod = env->GetMethodID(windowClass, "setPointerIcon", "(Landroid/view/PointerIcon;)V");
                        if (setPointerIconMethod) {
                            env->CallVoidMethod(window, setPointerIconMethod, nullptr);
                        }
                        env->DeleteLocalRef(windowClass);
                        env->DeleteLocalRef(window);
                    }
                }
            }
        }
        #endif
    }
    
    void showCursor() {
        #ifdef GEODE_IS_ANDROID
        // Android will show cursor automatically when needed
        #endif
    }
    
    void onQuit() {
        PlayLayer::onQuit();
        showCursor();
    }
    
    void pauseGame(bool paused) {
        PlayLayer::pauseGame(paused);
        if (paused) {
            showCursor();
        }
    }
    
    void levelComplete() {
        PlayLayer::levelComplete();
        showCursor();
    }
};

GEODE_API void GEODE_DLL geode_load(Mod* mod) {
    log::info("Hide Cursor for Android mod loaded!");
}

GEODE_API void GEODE_DLL geode_unload() {
    log::info("Hide Cursor for Android mod unloaded");
}
