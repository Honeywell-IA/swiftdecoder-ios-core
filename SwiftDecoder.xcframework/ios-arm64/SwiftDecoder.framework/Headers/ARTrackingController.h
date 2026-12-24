#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "ARTrackPlayback.h"
#import "HSMDecodeResultArray.h"

/** @brief Image-space detection submitted to the shared tracker. */
@interface ARTrackingDetection : NSObject
/** @brief Eight coordinates ordered top-left, top-right, bottom-right, bottom-left. */
@property (nonatomic, copy, readonly) NSArray<NSNumber *> *corners;
/** @brief Stable identity used to associate this detection across frames. */
@property (nonatomic, copy, readonly) NSString *key;
/** @brief Object returned with the corresponding tracked overlay. */
@property (nonatomic, strong, readonly, nullable) id payload;
/** @brief Creates a detection with image-space corners, an identity key, and an optional payload. */
- (instancetype)initWithCorners:(NSArray<NSNumber *> *)corners
                             key:(NSString *)key
                         payload:(nullable id)payload;
@end

@interface ARTrackingFrame : NSObject
@property (nonatomic, assign) int64_t frameNumber;
@property (nonatomic, assign) NSInteger generation;
@property (nonatomic, assign) NSInteger scale;
@property (nonatomic, assign) int width;
@property (nonatomic, assign) int height;
@property (nonatomic, assign) int64_t captureNanoseconds;
@property (nonatomic, assign) BOOL processed;
@property (nonatomic, copy, nullable) NSData *pixels;
@end

@interface ARTrackingController : NSObject

@property (nonatomic, copy, nullable) void (^updateHandler)(NSArray<ARPlayedTrack *> *tracks);
@property (nonatomic, readonly, getter=isActive) BOOL active;
@property (nonatomic, readonly) NSInteger playbackGeneration;
/** @brief Main-thread membership version for overlay reconciliation. */
@property (nonatomic, readonly) NSUInteger playbackMembershipVersion;
+ (ARTrackingController*) getInstance;
- (BOOL)start;
- (void)stop;
- (void)clear;
/** @brief Returns whether the frame belongs to the current active tracking session. */
- (BOOL)isCurrentFrame:(nullable ARTrackingFrame *)frame;
/** @brief Samples capture-time overlay positions for a display refresh; call on the main thread. */
- (NSArray<ARPlayedTrack *> *)tracksForDisplayAtNanoseconds:(int64_t)nanoseconds;
/** @brief Returns reusable main-thread geometry, valid until the next sample; not a snapshot. */
- (NSArray<ARPlaybackTrack *> *)presentationTracksForDisplayAtNanoseconds:(int64_t)nanoseconds;
/** @brief Copies borrowed image rows before returning; owned storage is reused only after queued tracking finishes. */
- (nullable ARTrackingFrame *)trackFrame:(const unsigned char *)image
																	 width:(int)width
																	height:(int)height
															 rowStride:(int)rowStride
														 decodeFrame:(BOOL)decodeFrame
									 captureTimeNanoseconds:(int64_t)captureTimeNanoseconds;
- (void)processFrame:(const unsigned char *)image width:(int)width height:(int)height;
- (void)submitDecodeResults:(HSMDecodeResultArray *)results;
- (void)submitDecodeResults:(HSMDecodeResultArray *)results forFrame:(nullable ARTrackingFrame *)frame;
/** @brief Submits non-barcode detections for the frame that produced them. */
- (void)submitTrackingDetections:(NSArray<ARTrackingDetection *> *)detections
                         forFrame:(nullable ARTrackingFrame *)frame;

@end
