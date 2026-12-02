#import "AppsFlyerHelper.h"
NS_ASSUME_NONNULL_BEGIN
typedef NS_ENUM(NSInteger, VLPlayTrackingDeliveryResult) {
    VLPlayTrackingDeliveryAccepted, VLPlayTrackingDeliveryRetry, VLPlayTrackingDeliveryRejected
};
/** Optional event destination. Calls use a private serial background worker. initialize must be idempotent.
 * Credentials belong to the adapter. Return YES only when the event was accepted.
 * Marshal vendor APIs to their required thread; never wait on a tracking call.
 * Pending retries are RAM-only/bounded100. Accepted means adapter ownership, not server acknowledgment.
 * Do not call tracking recursively from adapter methods. */
@protocol VLPlayTrackingLifecycle <NSObject>
@property (nonatomic, readonly, copy) NSString *providerId;
- (void)setUserId:(NSString *)userId;
- (void)initialize;
- (void)setEnabled:(BOOL)enabled;
@end
@protocol VLPlayTrackingProvider <VLPlayTrackingLifecycle>
- (BOOL)trackEvent:(NSString *)name parameters:(NSDictionary *)parameters;
@optional
/** Permanent rejection removes an unsupported/invalid event. NO/exception remains retryable
 * and never blocks following events. Retries occur on the next emit/flush pulse. */
- (VLPlayTrackingDeliveryResult)deliverEvent:(NSString *)name parameters:(NSDictionary *)parameters;
@end
@protocol VLPlayTrackingAttributionProvider <VLPlayTrackingLifecycle>
- (BOOL)handleURL:(NSURL *)url options:(NSDictionary *)options;
- (BOOL)continueUserActivity:(NSUserActivity *)activity restorationHandler:(void (^ _Nullable)(NSArray * _Nullable))handler;
- (NSDictionary *)attributionSnapshot;
@end
/** Optional identity pulse on the provider worker. */
@protocol VLPlayTrackingIdentityProvider <VLPlayTrackingLifecycle>
- (void)refreshIdentityObservation;
@end
/** Neutral facade; inherited legacy event APIs remain compatible. Default primary: AppsFlyer.
 * Configure before SDK bootstrap. Additional destinations are opt-in, independent of afEvents. */
@interface VLPlayTracking : AppsFlyerHelper
+ (void)registerProvider:(id<VLPlayTrackingProvider>)provider enabled:(BOOL)enabled;
+ (void)registerAttributionProvider:(id<VLPlayTrackingAttributionProvider>)provider enabled:(BOOL)enabled;
+ (void)selectAttributionProvider:(NSString *)providerId;
+ (NSString *)attributionProviderId;
/** Last completed cached snapshot; requests refresh without calling vendor synchronously. */
+ (NSDictionary *)primaryAttribution;
+ (NSDictionary *)diagnosticsForProvider:(NSString *)providerId;
+ (void)setProvider:(NSString *)providerId enabled:(BOOL)enabled;
+ (void)flushProviders;
+ (void)clearProviderIdentity;
@end
NS_ASSUME_NONNULL_END
