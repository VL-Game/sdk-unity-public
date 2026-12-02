#import <Foundation/Foundation.h>
NS_ASSUME_NONNULL_BEGIN
/** Optional B1 SPI. Capture before an asynchronous vendor ID read. No auth retry or logout. */
@interface VLPlayTrackingIdentityObservation : NSObject
+ (nullable instancetype)captureProvider:(NSString *)provider appId:(NSString *)appId userId:(NSString *)userId sandbox:(BOOL)sandbox;
- (void)submitInstallId:(nullable NSString *)installId whileCurrent:(BOOL (^)(void))current;
@end
NS_ASSUME_NONNULL_END
