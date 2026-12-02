//
//  CAKeyboardManager.h
//  CorpnPass
//
//  Created by windtersharp on 2018/12/3.
//  Copyright © 2018 Shanghai Electronic Certification Authority Co.,Ltd. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class CAKeyboardManager;

@protocol CAKeyboardObserving <NSObject>

@optional
- (void)keyboadManager:(CAKeyboardManager *)keyboadManager keyboardWillShowWithBounds:(CGRect)bounds  animationDuration:(NSTimeInterval)duration;
- (void)keyboadManager:(CAKeyboardManager *)keyboadManager keyboardWillHideWithBounds:(CGRect)bounds  animationDuration:(NSTimeInterval)duration;

- (void)keyboadManager:(CAKeyboardManager *)keyboadManager keyboardWillShow:(NSNotification *)noti;
- (void)keyboadManager:(CAKeyboardManager *)keyboadManage  keyboardWillHide:(NSNotification *)noti;

@end

@interface CAKeyboardManager : NSObject

@property (nonatomic, assign, readonly) BOOL keyboardVisible;
@property (nonatomic, assign, readonly) CGRect keybordBounds;
@property (nonatomic, assign, readonly) NSTimeInterval keyboardAnimationDuration;

+ (instancetype)sharedInstance;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

- (void)addObserver:(NSObject<CAKeyboardObserving> *)observer;
- (void)removeObserver:(NSObject<CAKeyboardObserving> *)observer;

@end

NS_ASSUME_NONNULL_END
