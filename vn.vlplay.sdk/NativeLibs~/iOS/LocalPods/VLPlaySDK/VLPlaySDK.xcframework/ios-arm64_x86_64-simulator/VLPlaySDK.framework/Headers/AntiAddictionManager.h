//
//  AntiAddictionManager.h
//  VLPlaySDK
//
//  Server-driven anti-addiction manager (Decree 147/2024/NĐ-CP).
//  SDK sends heartbeats, polls status, shows warning/kick popups.
//  All time-tracking logic is server-side.
//

#import <Foundation/Foundation.h>
#import "AntiAddictionConfig.h"
#import "AntiAddictionStatus.h"

NS_ASSUME_NONNULL_BEGIN

@protocol AntiAddictionDelegate <NSObject>
- (void)antiAddictionDidLoadConfig:(AntiAddictionConfig *)config;
- (void)antiAddictionDidReceiveStatus:(AntiAddictionStatus *)status;
@optional
- (void)antiAddictionDidBecomeActive;
- (void)antiAddictionHealthReminderDue;
/// SDK-internal (the SDK is this delegate). A polled status names the session it was fetched
/// for, so a kick acts on that session only — never on a player who signed in after the poll
/// went out. When implemented it is called instead of -antiAddictionDidReceiveStatus: for polls.
- (void)antiAddictionDidReceiveStatus:(AntiAddictionStatus *)status forSession:(NSUInteger)session;
/// SDK-internal (the SDK is this delegate). Main queue, on every status or heartbeat answer of the
/// live session — not only changes — so the game can show the time left.
- (void)antiAddictionDidReceiveSnapshot:(VLPlayAntiAddictionSnapshot *)snapshot;
/// SDK-internal (the SDK is this delegate). Main queue, on every /sdk/config verdict that says
/// anti-addiction is off: the monitoring cycle that was running, if any, is over.
- (void)antiAddictionDidTurnOff;
@end

@interface AntiAddictionManager : NSObject

+ (instancetype)shared;

@property (nonatomic, weak, nullable) id<AntiAddictionDelegate> delegate;
@property (nonatomic, strong, readonly, nullable) AntiAddictionConfig *config;
@property (nonatomic, strong, readonly, nullable) AntiAddictionStatus *lastStatus;
@property (nonatomic, assign, readonly) BOOL sessionActive;
/// The last status or heartbeat answer of the session signed in now; nil before the first answer,
/// after a sign-out and once another player signed in. Parity Android `AntiAddictionManager.getSnapshot()`.
@property (nonatomic, strong, readonly, nullable) VLPlayAntiAddictionSnapshot *snapshot;

/// Used by Unity to verify that an event queued from native still belongs to the game session.
- (BOOL)isSnapshotCurrentForSession:(NSUInteger)session monitoringGeneration:(NSUInteger)cycle;

/// Tier 2 in force for `status`: its own `forceSignOut` when the status/heartbeat carried one (a
/// CMS change reaches a running game), else the config's, else YES. Parity Android
/// `AntiAddictionManager.forceSignOut(AntiAddictionStatus)`.
- (BOOL)forceSignOutForStatus:(nullable AntiAddictionStatus *)status;

- (void)initWithContext;
/// Asks for monitoring of the player signed in now. Does nothing while the CMS switch is off (the
/// last /sdk/config verdict said so): a later "on" verdict starts the signed-in player by itself.
- (void)startSession;
/// Stops monitoring (a final heartbeat goes out). When the game calls it for a signed-in player, a
/// later "on" verdict does not start that login again; -startSession does. It does not cancel a
/// time-up already handed to the game: its 60-second fallback still runs.
- (void)stopSession;
/// Asks the server for the status now. Foreground only: asked while the app is in the background,
/// nothing is sent there — the resume polls at once.
- (void)checkStatusNow;
/// SDK-internal: -checkStatusNow, and the answer reaches the delegate even if nothing in it changed.
/// The age form waits for it after the identity form (which may have saved the birth date). Only a
/// request sent after this call answers it, never one already on the way.
- (void)checkStatusNowAndDeliver;
/// SDK-internal: whether `status` is the answer to -checkStatusNowAndDeliver.
- (BOOL)statusAnswersRequest:(AntiAddictionStatus *)status;
/// SDK-internal: the SDK calls it with EVERY /sdk/config verdict, also one that arrives while a
/// player is being monitored (a host forwarding a second launch, a recovered fetch). Parity
/// Android `applyAntiAddictionVerdict`.
/// On: initialised once; the signed-in player is monitored (one pair of timers; a session already
/// running is left as it is; in the background the clock starts at resume) unless the game
/// stopped this login's monitoring with -stopSession.
/// Off: timers stop at once, no final heartbeat, answers still on their way are dropped,
/// `snapshot` becomes nil and -startSession does nothing until a verdict says on again.
- (void)applyFeatureVerdict:(BOOL)enabled signedIn:(BOOL)signedIn;
- (void)declareAge:(NSString *)dob forSession:(NSUInteger)session completion:(void (^)(BOOL saved))completion;

#pragma mark - Warning popup state

// VLPlaySDKManager checks this flag to debounce per-session warning popups (avoid spam every poll).
@property (atomic, assign) BOOL warningShownThisSession;

#pragma mark - Debug controls (demo / SDK debugger only)
// Opt-in for the two controls below in a Release build of the SDK, which is what every game
// ships: set by +[VLPlaySDKManager setVerboseLogging:]. A DEBUG build of the SDK always allows
// them. Without it they do nothing, so a QA command left in a distributed game cannot end a real
// session. Parity Android `BuildConfig.DEBUG || Common.sVerboseLogging` (review docs r2, 02/12/2026).
@property (class, atomic) BOOL debugControlsEnabled;
// Inject a mock status with shouldWarn=YES → fires delegate → host shows warn popup.
- (void)debugForceWarnPopup;
// Inject a mock status with shouldKick=YES → fires delegate → host shows kick popup
// (and signs the user out, mirroring real kick behaviour).
- (void)debugForceKickPopup;

@end

NS_ASSUME_NONNULL_END
