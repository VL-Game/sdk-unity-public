# Changelog — vn.vlplay.sdk.push.onesignal

## 0.1.0 — 2026-12-02 (with core 1.7.0)

- First OneSignal module: the OneSignal dependencies leave the core `vn.vlplay.sdk` (core 1.7.0,
  native 1.10.0 soft-links the vendor) and come with this package — Android
  `com.onesignal:OneSignal:5.1.10`, iOS `OneSignalXCFramework 5.5.1`.
- Registers with the core from `[RuntimeInitializeOnLoadMethod(SubsystemRegistration)]`; the assembly is
  `[assembly: AlwaysLinkAssembly]` so IL2CPP keeps it.
- Needs core **1.7.0** or later (`compatibleCore >=1.7.0 <2.0.0`).
