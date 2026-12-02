# VLPlay — Firebase module (`vn.vlplay.sdk.firebase`)

> **0.1.0 (2026-12-02), with core 1.7.0.** For the native VLPlay SDK 1.10.0, which soft-links Firebase.

Brings Firebase: on Android, Firebase Analytics and the string resources written from `google-services.json`; on iOS, FirebaseCore (`FIRApp configure` at launch) into a Unity build of the VLPlay SDK. From core **1.7.0** the core package
`vn.vlplay.sdk` no longer declares Firebase: a game adds this package next to it when it uses the
feature, and leaves it out otherwise. Game code does not change.

## What the package carries

| Piece | What it does |
|---|---|
| `Editor/VLPlayFirebaseDependencies.xml` | External Dependency Manager (EDM4U) file with the Firebase Android SDK and iOS pod, at the pins the native SDK is built against |
| `Runtime/FirebaseModuleBootstrap.cs` | Registers the module with the core before the first scene (`[RuntimeInitializeOnLoadMethod]`, `[assembly: AlwaysLinkAssembly]`) |
| `VLPlayModule.json` | What the build checks: the module id, the core range (`>=1.7.0 <2.0.0`), the assembly and the dependency file |

## Install

Package Manager ▸ add the package from the same source as `vn.vlplay.sdk` (git URL with the tag
`vn.vlplay.sdk.firebase/0.1.0`, or the tarball next to the core's). It depends on `vn.vlplay.sdk` **1.7.0**.
Then resolve dependencies as for the core (`Assets/Plugins/Android` must exist — the VLPlaySettings
setup checklist creates it).

The build refuses: two copies of the module, a module released for another core, a bootstrap that did
not compile, or a missing dependency file. With the module present, the Android build also requires
its Gradle dependency to be resolved.

## Without this package

- Android: the SDK skips Firebase Analytics with one log line, and the build writes no resources from `VLPlaySettings.androidGoogleServicesJsonPath` (it says so when the path is set). Push through OneSignal does not need them.
- iOS: FirebaseCore is not in the app. `GoogleService-Info.plist` is still copied when `VLPlaySettings.iosGoogleServicePlistPath` names one, because Google Sign-In reads `CLIENT_ID` from it (after the CMS `googleIosClientId`) and the build writes its `REVERSED_CLIENT_ID` as the URL scheme.

The Init log line names the modules in the build, for example
`[VLPlay] Vendor modules in this build: AppsFlyer, OneSignal. Not in this build: Firebase (...)`.
