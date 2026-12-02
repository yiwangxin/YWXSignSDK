//
//  CALocalAuthentication.h
//  CorpnPass
//
//  Created by windtersharp on 2018/12/25.
//  Copyright © 2018 Shanghai Electronic Certification Authority Co.,Ltd. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <LocalAuthentication/LocalAuthentication.h>

typedef void(^CALocalAuthenticationCompletionHandler)(BOOL success, NSError *error);

typedef NS_ENUM(NSUInteger, CALocalAuthBiometryType) {
    CALocalAuthBiometryTypeNone = 0,
    CALocalAuthBiometryTypeTouchID = 1,
    CALocalAuthBiometryTypeFaceID = 2
};

@interface CALocalAuthentication : NSObject

+ (BOOL)isSupportBiometryType:(CALocalAuthBiometryType)type;
+ (BOOL)isSupportBiometryType:(CALocalAuthBiometryType)type  error:(NSError **)error;
+ (CALocalAuthBiometryType)currentBiometryType; // 需要先调用对应的isSupportBiometryType

+ (BOOL)isLockedTouchID;
+ (BOOL)isLockedFaceID;

+ (void)localAuthWithBiometryType:(CALocalAuthBiometryType)type reason:(NSString *)reason completion:(CALocalAuthenticationCompletionHandler)completion;

@end
