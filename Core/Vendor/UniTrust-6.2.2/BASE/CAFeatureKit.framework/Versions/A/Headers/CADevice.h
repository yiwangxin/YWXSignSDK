//
//  CADevice.h
//  CAYCT
//
//  Created by windtersharp on 2021/3/23.
//  Copyright © 2021 windter@126.com. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface CADevice : NSObject

+ (NSString *)machine;

+ (UIEdgeInsets)safeAreaInsets;

+ (BOOL)isIphoneXSeries;
+ (BOOL)isPortrait;

+ (CGSize)screenSize;

+ (CGFloat)statusBarHeight;
+ (CGFloat)navigationBarHeight;
+ (CGFloat)tabBarHeight; // 包含安全区

@end

NS_ASSUME_NONNULL_END
