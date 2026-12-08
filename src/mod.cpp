// Epona Free Camera fix (temporary workaround for TwilitRealm/dusklight#2710).
//
// With Free Camera enabled, the right stick rotates the camera twice while riding Epona: once in
// the original horseback camera (dCamera_c::rideCamera, which reads mPadInfo.mCStick.mLastPosX)
// and once in the PC-only dCamera_c::freeCamera(). The horseback copy is much faster, so manual
// rotation feels wrong on horseback.
//
// This mod hides the C-stick from rideCamera while Free Camera owns the view. Ownership is recorded
// after each freeCamera() update, because the camera clears mCamParam.mManualMode before rideCamera()
// runs. The stick is restored just before freeCamera() runs. Free Camera therefore handles manual
// rotation alone, while the automatic horseback follow still runs normally.
//
// Limitation: Free Camera only takes ownership after the stick has moved, so the first stick push
// after enabling Free Camera may still be applied once by the horseback camera.

#include "global.h"

#include "d/d_camera.h"
#include "mods/service.hpp"
#include "mods/svc/hook.h"
#include "mods/svc/hook.hpp"
#include "mods/svc/log.h"

DEFINE_MOD();
IMPORT_SERVICE(HookService, svc_hook);
IMPORT_SERVICE(LogService, svc_log);

#if TARGET_PC

DEFINE_HOOK(&dCamera_c::rideCamera, EponaRideCamera);
DEFINE_HOOK(&dCamera_c::freeCamera, EponaFreeCamera);

namespace {

// True when Free Camera owned the view at the end of its last update. Recorded after freeCamera()
// runs, because the camera clears mManualMode before rideCamera() each frame.
bool g_freeCameraActive = false;

// C-stick values hidden from rideCamera for the current call. Only valid while g_camera is set.
dCamera_c* g_camera = nullptr;
f32 g_savedStickX = 0.0f;
f32 g_savedStickY = 0.0f;

void restore_stick() {
    if (g_camera == nullptr) {
        return;
    }
    auto& cstick = g_camera->mPadInfo.mCStick;
    cstick.mLastPosX = g_savedStickX;
    cstick.mLastPosY = g_savedStickY;
}

void hide_stick() {
    if (g_camera == nullptr) {
        return;
    }
    auto& cstick = g_camera->mPadInfo.mCStick;
    cstick.mLastPosX = 0.0f;
    cstick.mLastPosY = 0.0f;
}

HookAction on_ride_camera_pre(ModContext*, void* args, void*, void*) {
    auto* camera = mods::arg<dCamera_c*>(args, 0);
    // Only hide the stick while Free Camera owns the view. Otherwise horseback control is unchanged.
    if (!g_freeCameraActive) {
        return HOOK_CONTINUE;
    }

    g_camera = camera;
    g_savedStickX = camera->mPadInfo.mCStick.mLastPosX;
    g_savedStickY = camera->mPadInfo.mCStick.mLastPosY;
    hide_stick();
    return HOOK_CONTINUE;
}

void on_ride_camera_post(ModContext*, void*, void*, void*) {
    // Put the real stick values back so later code in the frame sees the unmodified input.
    restore_stick();
    g_camera = nullptr;
}

HookAction on_free_camera_pre(ModContext*, void*, void*, void*) {
    // freeCamera() is called from inside rideCamera(). Give it the real stick input back.
    restore_stick();
    return HOOK_CONTINUE;
}

void on_free_camera_post(ModContext*, void* args, void*, void*) {
    auto* camera = mods::arg<dCamera_c*>(args, 0);
    g_freeCameraActive = camera->mCamParam.mManualMode != 0;
}

}  // namespace

#endif  // TARGET_PC

extern "C" {

MOD_EXPORT ModResult mod_initialize(ModError* error) {
#if TARGET_PC
    if (mods::hook::add_pre<EponaRideCamera>(on_ride_camera_pre) != MOD_OK ||
        mods::hook::add_post<EponaRideCamera>(on_ride_camera_post) != MOD_OK ||
        mods::hook::add_pre<EponaFreeCamera>(on_free_camera_pre) != MOD_OK ||
        mods::hook::add_post<EponaFreeCamera>(on_free_camera_post) != MOD_OK)
    {
        return mods::set_error(error, MOD_ERROR, "failed to hook dCamera_c camera functions");
    }
    svc_log->info(mod_ctx, "epona_fix initialized");
#endif
    return MOD_OK;
}

MOD_EXPORT ModResult mod_update(ModError*) {
    return MOD_OK;
}

MOD_EXPORT ModResult mod_shutdown(ModError*) {
    svc_log->info(mod_ctx, "epona_fix unloaded");
    return MOD_OK;
}

}
