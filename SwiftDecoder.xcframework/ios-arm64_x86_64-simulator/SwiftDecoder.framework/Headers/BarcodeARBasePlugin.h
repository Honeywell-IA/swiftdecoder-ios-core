//
//  BarcodeARBasePlugin.h
//  SwiftDecoder
//
//  Created by H454944 on 05/03/24.
//

typedef enum {
     CSV_READ_FAILED,
     CSV_FILE_HDR_MISSING,
     CSV_READ_NO_BARCDOES,
     CSV_FILE_ALREADY_LOADED
} MasterListScanError;

typedef MasterListScanError SwiftFindError;

typedef enum
{
    FETCH_MASTERLIST,
    MATCH_MASTERLIST_DATA
} ScanMode;

#import <UIKit/UIKit.h>
#import "AROverlayView.h"
#import "ARBasePlugin.h"
#import "HSMDecoder.h"

NS_ASSUME_NONNULL_BEGIN

@class ARPlayedTrack;

@interface ARTrackedOverlayFrame : NSObject
@property (nonatomic, assign, readonly) NSInteger trackID;
@property (nonatomic, copy, readonly) NSString *key;
@property (nonatomic, copy, readonly) NSArray<NSNumber *> *corners;
@property (nonatomic, strong, readonly, nullable) id payload;
- (instancetype)initWithTrackID:(NSInteger)trackID
                             key:(NSString *)key
                         corners:(NSArray<NSNumber *> *)corners
                         payload:(nullable id)payload;
@end

@interface BarcodeARBasePlugin : ARBasePlugin

@property (nonatomic, strong) UIColor *frameColor;
@property (nonatomic, strong) UIColor *touchColor;

/**
@brief This method changes the color of the Accent(frame and number text)

@param color accent color that has to be set
*/
- (void)setAccentColor:(UIColor *)color;

/**
@brief  Only override drawRect: if you perform custom drawing. An empty implementation adversely affects performance during animation.

@param rect The portion of the view’s bounds that needs to be updated.
*/
-(void)drawRect:(CGRect)rect;

/**
* @brief Called when video preview comes to the foreground. This should be used to initialize the plug-in on each scan attempt.
*/
- (void)onStart;

/**
* @brief Called when a barcode(s) has been decoded in the image
*
* @param results
*      An array results for all decode barcodes
*/
-(void)onDecode:(HSMDecodeResultArray *)results;

/**
* @brief Called each time a frame cannot be successfully decoded
*/
-(void)onDecodeFailed;

///**
//* @brief sets the  image icon for stock plugin view
//*
//* @param image
//*      UIImage that needs to be set as icon.
//*/
//-(AROverlayView*) getAROverlayViewInst;

-(void)onTouchWithPoint:(CGPoint)touchPoint;

/** @brief Starts display-refresh rendering for the active shared tracker. */
- (void)startTrackingDisplay;
/** @brief Stops this plugin's tracker display updates. */
- (void)stopTrackingDisplay;
/** @brief Forgets per-track views and smoothing state for a new scan session. */
- (void)resetTrackingPresentation;
/** @brief Allows subclasses to suspend tracked drawing while capturing results. */
- (BOOL)shouldRenderTrackedOverlays;
/** @brief Updates plugin-specific overlay views from the shared tracker. */
- (void)updateTrackedBarcodes:(NSArray<ARPlayedTrack *> *)tracks;
/** @brief Opts a barcode AR plugin into the shared tracker pipeline. */
- (BOOL)usesARTracking;
/** @brief Whether this plugin currently participates in a running tracker session. */
- (BOOL)isARTrackingActive;
/** @brief Processes one real decoder result batch, never an animation frame. */
- (void)processTrackedDecodeResults:(HSMDecodeResultArray *)results;
/** @brief Configures display-only tracked overlay state without result callbacks. */
- (void)configureTrackedOverlayViews:(NSMutableArray *)overlays;
/** @brief Whether tracked overlays rotate with the barcode. */
- (BOOL)shouldRotateTrackedOverlay;
/** @brief Whether real decode batches need the plugin's overlay configuration hook. */
- (BOOL)requiresTrackedDecodeConfiguration;
/** @brief Lets non-barcode overlays consume tracker samples without exposing tracker internals. */
- (BOOL)usesGenericTrackedOverlayFrames;
/** @brief Updates plugin-specific views from immutable track samples on the main thread. */
- (void)updateTrackedOverlayFrames:(NSArray<ARTrackedOverlayFrame *> *)tracks;
/** @brief Maps tracker image coordinates into this plugin's view using the active preview layer. */
- (CGPoint)trackedViewPointForImagePoint:(CGPoint)point imageSize:(CGSize)imageSize;
/** @brief Image size (tracker image space) of a generic tracked payload; used when usesGenericTrackedOverlayFrames is YES. */
- (CGSize)trackedImageSizeForPayload:(id)payload;
/** @brief Barcode data string associated with a generic tracked payload. */
- (NSString *)trackedBarcodeDataForPayload:(id)payload;
/** @brief Creates the overlay for a generic tracked payload. Returns a +1 retained object. */
- (AROverlayView *)trackedOverlayViewForPayload:(id)payload NS_RETURNS_RETAINED;
/** @brief Whether tracked overlay views are added as subviews. Default NO (outline layer only). */
- (BOOL)addsTrackedOverlaysAsSubviews;
/** @brief Whether the overlay's quad is drawn on the shared outline layer. Default YES. */
- (BOOL)drawsTrackedOutlineForOverlay:(AROverlayView *)overlay;
/** @brief Frame used to lay out a tracked overlay subview; return CGRectNull to hide it. */
- (CGRect)trackedFrameForOverlay:(AROverlayView *)overlay;
/** @brief Rotation (radians) applied to a tracked overlay subview. */
- (CGFloat)trackedRotationForOverlay:(AROverlayView *)overlay;
/** @brief Called on the main thread after tracked overlays were refreshed for a display frame. */
- (void)trackedOverlaysDidUpdate:(NSArray<AROverlayView *> *)overlays;

@end

NS_ASSUME_NONNULL_END
