# VLPlay — AppsFlyer tracking module (`vn.vlplay.sdk.tracking.appsflyer`)

> **0.1.0 (2026-12-02), with core 1.7.0.** For the native VLPlay SDK 1.10.0, which soft-links AppsFlyer.

Brings AppsFlyer attribution (install + re-engagement), OneLink (Universal Links / App Links, deferred deep links) and `VLPlaySDK.LogEvent` into a Unity build of the VLPlay SDK. From core **1.7.0** the core package
`vn.vlplay.sdk` no longer declares AppsFlyer: a game adds this package next to it when it uses the
feature, and leaves it out otherwise. Game code does not change.

## What the package carries

| Piece | What it does |
|---|---|
| `Editor/VLPlayAppsFlyerDependencies.xml` | External Dependency Manager (EDM4U) file with the AppsFlyer Android SDK and iOS pod, at the pins the native SDK is built against |
| `Runtime/AppsFlyerModuleBootstrap.cs` | Registers the module with the core before the first scene (`[RuntimeInitializeOnLoadMethod]`, `[assembly: AlwaysLinkAssembly]`) |
| `VLPlayModule.json` | What the build checks: the module id, the core range (`>=1.7.0 <2.0.0`), the assembly and the dependency file |

## Install

Package Manager ▸ add the package from the same source as `vn.vlplay.sdk` (git URL with the tag
`vn.vlplay.sdk.tracking.appsflyer/0.1.0`, or the tarball next to the core's). It depends on `vn.vlplay.sdk` **1.7.0**.
Then resolve dependencies as for the core (`Assets/Plugins/Android` must exist — the VLPlaySettings
setup checklist creates it).

The build refuses: two copies of the module, a module released for another core, a bootstrap that did
not compile, or a missing dependency file. With the module present, the Android build also requires
its Gradle dependency to be resolved.

## Without this package

- `VLPlaySDK.LogEvent` does nothing and logs one line the first time it is called.
- `VLPlaySDK.IsFeatureEnabled(VLPlayFeature.AppsFlyerTracking)` answers `false`, whatever the CMS says.
- OneLink is off: the build declares no Associated Domains (iOS) or App Links filter (Android) for `VLPlaySettings.oneLinkDomains` and logs a warning when the field is filled; a tap on a OneLink opens it in the browser. The native SDK never holds a link waiting for AppsFlyer.
- Push-notification deep links (`VLPlayEvents.OnDeepLink` from a notification tap) do not depend on this module.

The Init log line names the modules in the build, for example
`[VLPlay] Vendor modules in this build: AppsFlyer, OneSignal. Not in this build: Firebase (...)`.
