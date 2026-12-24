/* HONEYWELL CONFIDENTIAL AND PROPRIETARY!
 *
 * SwiftDecoder Mobile Decoding Software
 * 2015 Hand Held Products, Inc. d/b/a
 * Honeywell Scanning and Mobility
 * Patent(s): https://www.honeywellaidc.com/Pages/patents.aspx
 */

//
//  HSMDecodeResultArray.h
//  HSMDecoderAPI
//
//  Created by eltodesc on 11/29/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "BarcodeBounds.h"
#import "HSMDecodeResult.h"

/**
 *  @brief This class contains all the necessary information obtained during a barcode scan event.
 */
@interface HSMDecodeResultArray : NSObject
{
    @private
    NSMutableArray *results;
}

/**
 * @brief This method returns the number of decode results in the array
 *
 * @return
 *   A number of decode results in the array
 */
- (int) count;

/**
 * @brief This method returns the DecodeResult at the specified index
 *
 * @param index
 *   The index of the DecodeResult
 *
 * @return
 *   The DecodeResult object
 */
-(HSMDecodeResult*)resultAtIndex:(NSUInteger)index;

/**
* @brief Add a DecodeResult object to the array
*
* @param result
*   A retained DecodeResult. This method consumes the caller's ownership;
*   do not release that ownership again after adding the result.
*/
-(void)addObject:(HSMDecodeResult*)result;

/**
 * @brief This method remove all the DecodeResult onjects in the aray
 */
-(void)removeAllObjects;

/**
* @brief This method helps to remove the index of the object in the array
*
* @param index
*   The index of the object to remove
*/
-(HSMDecodeResult *)removeObjectAtIndex:(NSUInteger)index;

/**
 * @brief This method will provide all the selected objects from the array
 */
- (NSArray *)getAllObjects;

@end
