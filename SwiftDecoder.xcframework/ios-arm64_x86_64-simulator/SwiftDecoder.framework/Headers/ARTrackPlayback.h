#import <Foundation/Foundation.h>

@interface ARPlayedTrack : NSObject
@property (nonatomic, assign, readonly) NSInteger trackID;
@property (nonatomic, copy, readonly) NSString *key;
@property (nonatomic, copy, readonly) NSArray<NSNumber *> *corners;
@property (nonatomic, strong, readonly, nullable) id payload;
@property (nonatomic, assign) int64_t confirmedNanoseconds;
- (instancetype)initWithTrackID:(NSInteger)trackID key:(NSString *)key corners:(NSArray<NSNumber *> *)corners payload:(nullable id)payload;
@end

/** @brief Main-thread presentation storage, valid only until the next sample or ingest; not a history snapshot. */
@interface ARPlaybackTrack : ARPlayedTrack
/** @brief Copies the current eight coordinates without boxing them. */
- (void)copyCoordinates:(float[8])coordinates;
@end

@interface ARTrackPlayback : NSObject

@property (nonatomic, assign, readonly) NSInteger generation;
@property (nonatomic, assign, readonly) int frameWidth;
@property (nonatomic, assign, readonly) int frameHeight;
@property (nonatomic, assign, readonly) int64_t delayNanoseconds;
@property (nonatomic, copy, readonly) NSArray<ARPlayedTrack *> *playedTracks;
/** @brief Reusable main-thread presentation objects; never retain as snapshots or share across threads. */
@property (nonatomic, copy, readonly) NSArray<ARPlaybackTrack *> *presentationTracks;
/** @brief Changes when track membership, generation, or image size changes. */
@property (nonatomic, assign, readonly) NSUInteger membershipVersion;
/** @brief Forward prediction cap for late measurements; zero preserves measured-only playback. */
@property (nonatomic, assign) int64_t maximumExtrapolationNanoseconds;
- (void)ingestFrameNumber:(int64_t)frameNumber
              generation:(NSInteger)generation
                   width:(int)width
                  height:(int)height
          captureTimeNs:(int64_t)captureTimeNanoseconds
          arrivalTimeNs:(int64_t)arrivalTimeNanoseconds
                  tracks:(NSArray<ARPlayedTrack *> *)tracks;
- (BOOL)sampleAtNanoseconds:(int64_t)nanoseconds;
- (int64_t)playbackTimeForNowNanoseconds:(int64_t)nowNanoseconds;
- (void)reset;

@end