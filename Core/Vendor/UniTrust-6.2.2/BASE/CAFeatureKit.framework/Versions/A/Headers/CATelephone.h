//
//  CATelephone.h
//  CorpnPass
//
//  Created by windtersharp on 2018/12/6.
//  Copyright © 2018 Shanghai Electronic Certification Authority Co.,Ltd. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN;

typedef NS_ENUM(NSUInteger, CACallState) {
    CACallStateUnknow = 0,
    CACallStateNoSimCard,
    CACallStateDialing,
    CACallStateIncoming,
    CACallStateConnected,
    CACallStateDisconnected
};

typedef void(^ __nullable CATelephoneCompletionHandler)(BOOL success, CACallState callState);

@interface CATelephone : NSObject

+ (instancetype)sharedInstance;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

- (void)call:(NSString *)phoneNumber  atViewController:(UIViewController *)viewController completionHandler:(CATelephoneCompletionHandler)completionHandler;


@end

NS_ASSUME_NONNULL_END;
