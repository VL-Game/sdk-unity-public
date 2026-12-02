# VLPlay — OneSignal push module (`vn.vlplay.sdk.push.onesignal`)

> **0.1.0 (2026-12-02), with core 1.7.0.** For the native VLPlay SDK 1.10.0, which soft-links OneSignal.

Brings OneSignal push (init with the CMS `onesignalAppId`, login/logout with the VLPlay account) and, on iOS, the Push Notifications capability (`aps-environment`) into a Unity build of the VLPlay SDK. From core **1.7.0** the core package
`vn.vlplay.sdk` no longer declares OneSignal: a game adds this package next to it when it uses the
feature, and leaves it out otherwise. Game code does not change.

## What the package carries

| Piece | What it does |
|---|---|
| `Editor/VLPlayOneSignalDependencies.xml` | External Dependency Manager (EDM4U) file with the OneSignal Android SDK and iOS pod, at the pins the native SDK is built against |
| `Runtime/OneSignalModuleBootstrap.cs` | Registers the module with the core before the first scene (`[RuntimeInitializeOnLoadMethod]`, `[assembly: AlwaysLinkAssembly]`) |
| `VLPlayModule.json` | What the build checks: the module id, the core range (`>=1.7.0 <2.0.0`), the assembly and the dependency file |

## Install

Package Manager ▸ add the package from the same source as `vn.vlplay.sdk` (git URL with the tag
`vn.vlplay.sdk.push.onesignal/0.1.0`, or the tarball next to the core's). It depends on `vn.vlplay.sdk` **1.7.0**.
Then resolve dependencies as for the core (`Assets/Plugins/Android` must exist — the VLPlaySettings
setup checklist creates it).

The build refuses: two copies of the module, a module released for another core, a bootstrap that did
not compile, or a missing dependency file. With the module present, the Android build also requires
its Gradle dependency to be resolved.

## Without this package

- The native SDK does not start OneSignal; with a CMS `onesignalAppId` the Android SDK logs one line that push is off (the iOS SDK says so only in a debug native build).
- iOS: the build writes no `aps-environment` (no Push Notifications capability), and `VLPlaySettings.iosPushProductionEntitlement` has no effect.
- `VLPlayEvents.OnDeepLink` keeps working for every other source; with no push provider no notification arrives to tap.

The Init log line names the modules in the build, for example
`[VLPlay] Vendor modules in this build: AppsFlyer, OneSignal. Not in this build: Firebase (...)`.
