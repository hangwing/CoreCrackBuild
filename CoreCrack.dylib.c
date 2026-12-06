#include <Foundation/Foundation.h>
#include <objc/runtime.h>
#include <objc/message.h>
#include <substrate.h>
#include <dispatch/dispatch.h>

extern void _CoreOfflineBootstrap();
extern void _CoreOfflinePrepare();
extern void _CoreOfflineFinalize();

static BOOL (*orig_ShenbaoGate_authorized)(id, SEL) = NULL;
static void (*orig_ShenbaoGate_activate)(id, SEL, id) = NULL;
static void (*orig_ShenbaoAuthProtocol_activate)(id, SEL, id, id) = NULL;
static void (*orig_ShenbaoAuthProtocol_heartbeat)(id, SEL, id, long long, BOOL) = NULL;
static void (*orig_ShenbaoAuthProtocol_refresh)(id, SEL, id) = NULL;
static void (*orig_QXWatcher_checkLicense)(id, SEL, id) = NULL;
static void (*orig_QXWatcher_revoke)(id, SEL, id) = NULL;
static long long (*orig_CoreLicenseLatch_expiryUnix)(id, SEL) = NULL;
static long long (*orig_CoreLicenseLatch_expiryDeadline)(id, SEL) = NULL;
static long long (*orig_ShenbaoGate_nextRefresh)(id, SEL) = NULL;

BOOL hook_ShenbaoGate_authorized(id self, SEL _cmd) { return YES; }

void hook_ShenbaoGate_activate(id self, SEL _cmd, id completion) {
    if (completion) {
        Class ShenbaoAuthResult = objc_getClass("ShenbaoAuthResult");
        if (ShenbaoAuthResult) {
            id result = [[ShenbaoAuthResult alloc] init];
            if ([result respondsToSelector:@selector(setExpiryUnix:)]) {
                ((void(*)(id, SEL, long long))objc_msgSend)(result, @selector(setExpiryUnix:), 4102444799LL);
            }
            if ([result respondsToSelector:@selector(setAuthorized:)]) {
                ((void(*)(id, SEL, BOOL))objc_msgSend)(result, @selector(setAuthorized:), YES);
            }
            if ([result respondsToSelector:@selector(setRefreshToken:)]) {
                ((void(*)(id, SEL, id))objc_msgSend)(result, @selector(setRefreshToken:), @"offline_bypass_token");
            }
            ((void(^)(id))completion)(result);
            return;
        }
    }
    if (orig_ShenbaoGate_activate) orig_ShenbaoGate_activate(self, _cmd, completion);
}

void hook_ShenbaoAuthProtocol_activate(id self, SEL _cmd, id code, id completion) {
    if (completion) {
        Class ShenbaoAuthResult = objc_getClass("ShenbaoAuthResult");
        if (ShenbaoAuthResult) {
            id result = [[ShenbaoAuthResult alloc] init];
            if ([result respondsToSelector:@selector(setExpiryUnix:)]) {
                ((void(*)(id, SEL, long long))objc_msgSend)(result, @selector(setExpiryUnix:), 4102444799LL);
            }
            if ([result respondsToSelector:@selector(setAuthorized:)]) {
                ((void(*)(id, SEL, BOOL))objc_msgSend)(result, @selector(setAuthorized:), YES);
            }
            if ([result respondsToSelector:@selector(setRefreshToken:)]) {
                ((void(*)(id, SEL, id))objc_msgSend)(result, @selector(setRefreshToken:), @"offline_bypass_token");
            }
            ((void(^)(id))completion)(result);
            return;
        }
    }
    if (orig_ShenbaoAuthProtocol_activate) orig_ShenbaoAuthProtocol_activate(self, _cmd, code, completion);
}

void hook_ShenbaoAuthProtocol_heartbeat(id self, SEL _cmd, id creds, long long gen, BOOL mayRefresh) {}

void hook_ShenbaoAuthProtocol_refresh(id self, SEL _cmd, id completion) {
    if (completion) {
        Class ShenbaoAuthResult = objc_getClass("ShenbaoAuthResult");
        if (ShenbaoAuthResult) {
            id result = [[ShenbaoAuthResult alloc] init];
            if ([result respondsToSelector:@selector(setExpiryUnix:)]) {
                ((void(*)(id, SEL, long long))objc_msgSend)(result, @selector(setExpiryUnix:), 4102444799LL);
            }
            if ([result respondsToSelector:@selector(setAuthorized:)]) {
                ((void(*)(id, SEL, BOOL))objc_msgSend)(result, @selector(setAuthorized:), YES);
            }
            if ([result respondsToSelector:@selector(setRefreshToken:)]) {
                ((void(*)(id, SEL, id))objc_msgSend)(result, @selector(setRefreshToken:), @"offline_bypass_token");
            }
            ((void(^)(id))completion)(result);
            return;
        }
    }
    if (orig_ShenbaoAuthProtocol_refresh) orig_ShenbaoAuthProtocol_refresh(self, _cmd, completion);
}

void hook_QXWatcher_checkLicense(id self, SEL _cmd, id completion) {
    if (completion) ((void(^)(BOOL))completion)(YES);
}

void hook_QXWatcher_revoke(id self, SEL _cmd, id completion) {}

long long hook_CoreLicenseLatch_expiryUnix(id self, SEL _cmd) { return 4102444799LL; }
long long hook_CoreLicenseLatch_expiryDeadline(id self, SEL _cmd) { return 4102444799LL; }
long long hook_ShenbaoGate_nextRefresh(id self, SEL _cmd) { return 4102444799LL; }

static void MSHookMessageEx(Class cls, SEL sel, IMP newImp, IMP *oldImp) {
    Method method = class_getInstanceMethod(cls, sel);
    if (!method) method = class_getClassMethod(cls, sel);
    if (method) {
        if (oldImp) *oldImp = method_getImplementation(method);
        method_setImplementation(method, newImp);
    }
}

__attribute__((constructor))
static void initialize_crack() {
    dispatch_async(dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0), ^{
        sleep(1);
        _CoreOfflineBootstrap();
        _CoreOfflinePrepare();
        _CoreOfflineFinalize();
        NSLog(@"[CoreCrack] CoreOffline 初始化完成");
        
        Class ShenbaoGate = objc_getClass("ShenbaoGate");
        if (ShenbaoGate) {
            MSHookMessageEx(ShenbaoGate, @selector(authorized), (IMP)hook_ShenbaoGate_authorized, (IMP*)&orig_ShenbaoGate_authorized);
            MSHookMessageEx(ShenbaoGate, @selector(activate:), (IMP)hook_ShenbaoGate_activate, (IMP*)&orig_ShenbaoGate_activate);
            MSHookMessageEx(ShenbaoGate, @selector(nextRefresh), (IMP)hook_ShenbaoGate_nextRefresh, (IMP*)&orig_ShenbaoGate_nextRefresh);
            NSLog(@"[CoreCrack] Hooked ShenbaoGate");
        }
        
        Class ShenbaoAuthProtocol = objc_getClass("ShenbaoAuthProtocol");
        if (ShenbaoAuthProtocol) {
            MSHookMessageEx(ShenbaoAuthProtocol, @selector(activate:completion:), (IMP)hook_ShenbaoAuthProtocol_activate, (IMP*)&orig_ShenbaoAuthProtocol_activate);
            MSHookMessageEx(ShenbaoAuthProtocol, @selector(performHeartbeatWithCredentials:generation:mayRefresh:), (IMP)hook_ShenbaoAuthProtocol_heartbeat, (IMP*)&orig_ShenbaoAuthProtocol_heartbeat);
            MSHookMessageEx(ShenbaoAuthProtocol, @selector(refreshWithCompletion:), (IMP)hook_ShenbaoAuthProtocol_refresh, (IMP*)&orig_ShenbaoAuthProtocol_refresh);
            NSLog(@"[CoreCrack] Hooked ShenbaoAuthProtocol");
        }
        
        Class QXWatcher = objc_getClass("QXGateController");
        if (!QXWatcher) QXWatcher = objc_getClass("QXLicenseWatcher");
        if (QXWatcher) {
            MSHookMessageEx(QXWatcher, @selector(checkLicenseQuietly:), (IMP)hook_QXWatcher_checkLicense, (IMP*)&orig_QXWatcher_checkLicense);
            MSHookMessageEx(QXWatcher, @selector(revokeAuthorizationAndShowGate:), (IMP)hook_QXWatcher_revoke, (IMP*)&orig_QXWatcher_revoke);
            NSLog(@"[CoreCrack] Hooked %@", [QXWatcher class]);
        }
        
        Class CoreLicenseLatch = objc_getClass("CoreLicenseLatch");
        if (CoreLicenseLatch) {
            MSHookMessageEx(CoreLicenseLatch, @selector(expiryUnix), (IMP)hook_CoreLicenseLatch_expiryUnix, (IMP*)&orig_CoreLicenseLatch_expiryUnix);
            MSHookMessageEx(CoreLicenseLatch, @selector(expiryDeadline), (IMP)hook_CoreLicenseLatch_expiryDeadline, (IMP*)&orig_CoreLicenseLatch_expiryDeadline);
            NSLog(@"[CoreCrack] Hooked CoreLicenseLatch");
        }
        
        NSLog(@"[CoreCrack] 破解初始化完成 - 永久授权已激活 (2099-12-31)");
    });
}