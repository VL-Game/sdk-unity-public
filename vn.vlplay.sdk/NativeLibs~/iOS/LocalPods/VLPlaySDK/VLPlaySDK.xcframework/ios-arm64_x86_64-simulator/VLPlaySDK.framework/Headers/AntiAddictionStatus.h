//
//  AntiAddictionStatus.h
//  VLPlaySDK
//
//  Server-driven anti-addiction status from GET /api/v1/anti-addiction/status.
//  Immutable after construction.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface AntiAddictionStatus : NSObject

@property (nonatomic, readonly) BOOL ageDeclarationRequired;
/// A negative value means the response did not include the interval. Zero disables the reminder.
@property (nonatomic, readonly) NSInteger healthReminderIntervalMinutes;

@property (nonatomic, copy, readonly) NSString *ageGroup; // "underage", "teen", "adult"
@property (nonatomic, assign, readonly) NSInteger totalPlayedTodayMinutes;
@property (nonatomic, assign, readonly) NSInteger remainingMinutesToday;
@property (nonatomic, assign, readonly) NSInteger currentSessionMinutes;
@property (nonatomic, assign, readonly) NSInteger remainingSessionMinutes;
@property (nonatomic, assign, readonly) BOOL curfewActive;
@property (nonatomic, copy, readonly, nullable) NSString *nextCurfewStart;
@property (nonatomic, assign, readonly) BOOL shouldWarn;
@property (nonatomic, assign, readonly) BOOL shouldKick;
@property (nonatomic, copy, readonly, nullable) NSString *kickReason;
// Server-authoritative fields (Decree 147 cooldown/warning batch, 2026-07).
@property (nonatomic, copy, readonly, nullable) NSString *warningMessage; // custom warn text
@property (nonatomic, copy, readonly, nullable) NSString *cooldownUntil;  // ISO8601 forced-break end
/// `forceSignOut` when this status/heartbeat carried it (@YES/@NO); nil when it did not — the config
/// then decides (`-[AntiAddictionManager forceSignOutForStatus:]`).
@property (nonatomic, strong, readonly, nullable) NSNumber *forceSignOut;
/// Seconds still playable today; -1 when the answer did not carry them (optional BE field).
@property (nonatomic, assign, readonly) NSInteger remainingSecondsToday;
/// Seconds left in this session; -1 when the answer did not carry them (optional BE field).
@property (nonatomic, assign, readonly) NSInteger remainingSessionSeconds;

+ (nullable instancetype)fromDictionary:(NSDictionary *)dict;

@end

/// What a game is told when anti-addiction time is up and the CMS lets the game end the session
/// itself (`forceSignOut: false`) — see `-[VLPlaySDKManagerDelegate sdkManagerAntiAddictionTimeUp:]`.
/// Server values, passed through verbatim: never derive a cooldown or a curfew time on the client.
/// Parity Android `sdk.vlplay.vn.antiaddiction.AntiAddictionTimeUp`.
@interface VLPlayAntiAddictionTimeUp : NSObject
/// `daily_limit_reached` / `session_limit_reached` / `curfew` / `cooldown`; @"" when the server sent none.
@property (nonatomic, copy, readonly) NSString *kickReason;
/// -1 = unlimited, or not in the answer (a heartbeat).
@property (nonatomic, assign, readonly) NSInteger remainingMinutesToday;
/// -1 = unlimited, or not in the answer (a heartbeat carries no session minutes).
@property (nonatomic, assign, readonly) NSInteger remainingSessionMinutes;
/// ISO-8601 instant the forced break ends, for `cooldown`; nil otherwise.
@property (nonatomic, copy, readonly, nullable) NSString *cooldownUntil;
/// ISO-8601 start of the next curfew; nil when the server sent none (a heartbeat).
@property (nonatomic, copy, readonly, nullable) NSString *nextCurfewStart;
/// CMS text for restricted players; @"" when unset.
@property (nonatomic, copy, readonly) NSString *warningMessage;

/// Session identifier used by the Unity bridge.
@property (nonatomic, readonly) NSUInteger sessionGeneration;
+ (instancetype)timeUpWithStatus:(AntiAddictionStatus *)status sessionGeneration:(NSUInteger)session;
@end

/// The anti-addiction state the SDK received last from the server (`GET /anti-addiction/status` or
/// the answer to a heartbeat), for a game that shows the time left itself — see
/// `-[VLPlaySDKManager antiAddictionSnapshot]` and `-[VLPlaySDKManagerDelegate sdkManagerAntiAddictionSnapshot:]`.
///
/// A snapshot, not a clock: every value is what the server said at `receivedAt`. The SDK asks the
/// server every few minutes, so count down from that instant on your side and take the next snapshot
/// as the truth. Never derive a limit, a cooldown or a curfew on the client.
///
/// Values the answer did not carry keep a "not known" value: -1 for numbers (a heartbeat before the
/// server update carries no session minutes; -1 also means "no limit" for the remaining fields, as
/// on the server), NO for `curfewActive`, nil for times, @"" for text. Immutable.
/// Parity Android `sdk.vlplay.vn.antiaddiction.AntiAddictionSnapshot`.
@interface VLPlayAntiAddictionSnapshot : NSObject
/// Session identifiers used by the Unity bridge.
@property (nonatomic, readonly) NSUInteger sessionGeneration;
@property (nonatomic, readonly) NSUInteger monitoringGeneration;
/// Minutes still playable today; -1 = no limit (or not known).
@property (nonatomic, assign, readonly) NSInteger remainingMinutesToday;
/// Minutes left before the per-session cap; -1 = no cap, or not in this answer.
@property (nonatomic, assign, readonly) NSInteger remainingSessionMinutes;
/// Minutes played in this session; -1 when the answer did not carry them.
@property (nonatomic, assign, readonly) NSInteger currentSessionMinutes;
/// Seconds still playable today, when the server sends them; -1 otherwise.
@property (nonatomic, assign, readonly) NSInteger remainingSecondsToday;
/// Seconds left in this session, when the server sends them; -1 otherwise.
@property (nonatomic, assign, readonly) NSInteger remainingSessionSeconds;
/// The server asks for the "time almost up" warning now.
@property (nonatomic, assign, readonly) BOOL shouldWarn;
/// Time is up: the server blocks play now.
@property (nonatomic, assign, readonly) BOOL shouldKick;
/// `daily_limit_reached` / `session_limit_reached` / `curfew` / `cooldown`; @"" when none.
@property (nonatomic, copy, readonly) NSString *kickReason;
/// Inside a curfew window; NO also when the answer did not say.
@property (nonatomic, assign, readonly) BOOL curfewActive;
/// ISO-8601 start of the next curfew; nil when none or not in this answer.
@property (nonatomic, copy, readonly, nullable) NSString *nextCurfewStart;
/// ISO-8601 end of the forced break (`cooldown`); nil otherwise.
@property (nonatomic, copy, readonly, nullable) NSString *cooldownUntil;
/// CMS text for restricted players; @"" when unset.
@property (nonatomic, copy, readonly) NSString *warningMessage;
/// When the SDK received this answer (device clock).
@property (nonatomic, strong, readonly) NSDate *receivedAt;
@end

NS_ASSUME_NONNULL_END
