/* HONEYWELL CONFIDENTIAL AND PROPRIETARY!
 *
 * SwiftDecoder Mobile Decoding Software
 * 2015 Hand Held Products, Inc. d/b/a
 * Honeywell Scanning and Mobility
 * Patent(s): https://www.honeywellaidc.com/Pages/patents.aspx
 */

//
//  DecodeManager.h
//  HSMDecoderAPI
//
//  Created by eltodesc on 11/13/13.
//
//
#include <stdint.h>

typedef  enum {
    PreviewSelectionModeSingle = 0,
    PreviewSelectionModeMultiple = 1
} PreviewSelectionMode;

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "HSMDecodeResult.h"
#import "HSMDecodeResultArray.h"

@interface DecodeManager : NSObject
{
    @private
    HSMDecodeResultArray* decodeResults;
}

/**
 * @brief Optional diagnostic callback around each native Decode invocation, including empty frames.
 * Times are monotonic system uptime seconds. Called synchronously on the decode queue;
 * keep the callback short and do not call SDK APIs from it. completed is NO if Decode throws.
 * Set to nil to disable diagnostics (the default). Does not include tracking or result conversion.
 */
@property (atomic, copy) void (^nativeDecodeMetricsHandler)(NSTimeInterval start,
        NSTimeInterval end, int width, int height, int resultCount, BOOL completed);

//static singelton methods
+ (DecodeManager*) getInstance;
+ (void) disposeInstance;

//member methods
- (int) hsmSetProperty:(int)property Value:(int) value;
- (int) hsmSetStringProperty:(int)property Value:(char*) value;
- (int) hsmGetProperty:(int)property;
- (NSString*) hsmGetStringProperty:(int)property;
- (int) hsmSetByteProperty:(int)property Value:(Byte*) value;

- (NSString*) reportDecoderVersion:(int)decoder;
- (NSData*) dumpDecoderSettings;
- (void) enableDecoding:(Boolean)enable;
- (void) setFreezeFrame:(Boolean)enable;
- (Boolean) isDecodingEnabled;
- (Boolean) isFreezeFrame;
- (void) setFreezeFrameMode:(Boolean)enable;
- (Boolean) isFreezeFrameMode;
- (HSMDecodeResultArray*) decode:(unsigned char *)image Width:(int)previewWidth Height:(int)previewHeight;
/** @brief Decodes with a cooperative per-call time budget; does not change subsequent decode calls. */
- (HSMDecodeResultArray*)decode:(unsigned char *)image Width:(int)previewWidth Height:(int)previewHeight maximumMilliseconds:(int)maximumMilliseconds;
-(void)setBoundCorrection:(int)boundCorrection;
-(BOOL)isBoundCorrectionEnabled;
-(int)setCodabarLength:(NSArray*)array;
-(NSArray*)getCodabarLength;
- (NSString*)getSymbologyString:(int)symb SymbEx:(int)symbEx;
-(void)objectDetectorDetect:(char*)image_data withWidth:(int)width withHeight:(int)height;
-(BOOL)enableMLROI;
-(void)disableMLROI;
-(int)ObjectDetectorGetXMinAtIndex:(int)index;
- (HSMDecodeResultArray*) decodeForMLROI:(unsigned char *)image Width:(int)previewWidth Height:(int)previewHeight;
-(BOOL)isMLROIEnabled;
-(int)objectDetectorGetNumberOfROIs;
//-(void)decodeMultiEngine :(CVPixelBufferRef) pixelBuffer;
-(HSMDecodeResultArray*)decodeMultiEngine :(char*) imgPtr withWidth:(int)imageWidth withHeight:(int)imageHeight;
-(HSMDecodeResultArray*)getResultsForMLROI;
-(void)setPreviewSelectionMode:(PreviewSelectionMode)mode;
-(PreviewSelectionMode)getPreviewSelectionMode;
-(void)setEntitlementID:(NSString*)entitlementID;
-(NSString*)getEntitlementID;
- (void) setFreezeFrameModeForSingleSelect:(Boolean)enable;
- (BOOL) allowFreezeModeForSingleSelect;
/**
 * @brief While a running PreviewSelectPlugin uses Single Auto Return, cap the
 * result-stream idle timeout at 100 ms. Disabling restores the configured timeout.
 * Result-bearing frames also stop at the next native progress callback once total
 * frame decode time reaches 200 ms, even if repeated results reset the idle clock.
 * Empty frames retain the normal 600 ms timeout. Full-frame geometry and result limits
 * are unchanged. This may reduce discovery of difficult secondary barcodes; it is not
 * a guarantee of complete scene coverage or a wall-clock return deadline.
 */
@property (atomic, assign) BOOL singleAutoReturnDecodeEnabled;
/** @brief Effective result-stream idle timeout, in milliseconds. */
- (NSInteger)effectiveDecodeResultIdleTimeoutMilliseconds;
- (void)configureMaxDecodeResultCount:(NSInteger)resultCount;
@end
