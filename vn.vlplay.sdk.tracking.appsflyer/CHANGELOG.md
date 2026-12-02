# Changelog — vn.vlplay.sdk.tracking.appsflyer

## 0.1.0 — 2026-12-02 (with core 1.7.0)

- First AppsFlyer module: the AppsFlyer dependencies leave the core `vn.vlplay.sdk` (core 1.7.0,
  native 1.10.0 soft-links the vendor) and come with this package — Android
  `com.appsflyer:af-android-sdk:6.14.0`, iOS `AppsFlyerFramework ~> 6.18`.
- Registers with the core from `[RuntimeInitializeOnLoadMethod(SubsystemRegistration)]`; the assembly is
  `[assembly: AlwaysLinkAssembly]` so IL2CPP keeps it.
- Needs core **1.7.0** or later (`compatibleCore >=1.7.0 <2.0.0`).
