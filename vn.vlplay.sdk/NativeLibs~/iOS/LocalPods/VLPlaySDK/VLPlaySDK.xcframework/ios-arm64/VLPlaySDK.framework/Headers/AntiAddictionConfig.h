//
//  AntiAddictionConfig.h
//  VLPlaySDK
//
//  Server-driven anti-addiction configuration from GET /api/v1/anti-addiction/config.
//  Immutable after construction.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Tier 2 of the anti-addiction config (Trung 26/11/2026): may the SDK sign the player out itself
/// when time is up? The one place the wire name lives — the contract may still rename it (Hub
/// AA-FORCE-SIGNOUT-TOGGLE). Read from config, status and heartbeat. Parity Android
/// `AntiAddictionConfig.FIELD_FORCE_SIGN_OUT`.
FOUNDATION_EXPORT NSString * const VLPlayAAForceSignOutKey;

@interface AntiAddictionAgeGroup : NSObject
@property (nonatomic, copy, readonly) NSString *name;
@property (nonatomic, assign, readonly) NSInteger minAge;
@property (nonatomic, assign, readonly) NSInteger maxAge; // -1 = no upper limit
- (instancetype)initWithName:(NSString *)name minAge:(NSInteger)minAge maxAge:(NSInteger)maxAge;
@end

@interface AntiAddictionConfig : NSObject

@property (nonatomic, readonly) NSInteger healthReminderIntervalMinutes;

@property (nonatomic, assign, readonly) BOOL enabled;
/// YES unless the server sent `forceSignOut: false`: absent means the SDK signs out, as before.
@property (nonatomic, assign, readonly) BOOL forceSignOut;
@property (nonatomic, assign, readonly) NSInteger underageMaxMinutesPerDay;
@property (nonatomic, assign, readonly) NSInteger underageMaxMinutesPerSession;
@property (nonatomic, assign, readonly) NSInteger teenMaxMinutesPerDay;
@property (nonatomic, assign, readonly) NSInteger teenMaxMinutesPerSession;
@property (nonatomic, assign, readonly) NSInteger adultMaxMinutesPerDay; // -1 = unlimited
@property (nonatomic, copy, readonly) NSArray<AntiAddictionAgeGroup *> *ageGroups;
@property (nonatomic, assign, readonly) BOOL curfewEnabled;
@property (nonatomic, assign, readonly) NSInteger curfewStartHour;
@property (nonatomic, assign, readonly) NSInteger curfewEndHour;
@property (nonatomic, copy, readonly) NSArray<NSString *> *curfewAppliesTo;
@property (nonatomic, assign, readonly) NSInteger warningIntervalMinutes;
@property (nonatomic, copy, readonly, nullable) NSString *warningMessage;
@property (nonatomic, assign, readonly) NSInteger cooldownHours;

+ (nullable instancetype)fromDictionary:(NSDictionary *)dict;
- (NSDictionary *)toDictionary;

@end

NS_ASSUME_NONNULL_END
