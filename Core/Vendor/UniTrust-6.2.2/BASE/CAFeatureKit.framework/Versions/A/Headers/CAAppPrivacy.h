//
//  CAAppPrivacy.h
//  UniTrust
//
//  Created by windtersharp on 2019/1/28.
//  Copyright © 2019 Shanghai Electronic Certification Authority Co.,Ltd. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, CAAppPrivacyType) {
    CAAppPrivacyTypeNone = 0,
    CAAppPrivacyTypeCamera,
    CAAppPrivacyTypePhotoAlbum,
};

@interface CAAppPrivacy : NSObject

+ (BOOL)needAlertUserPrivacy:(CAAppPrivacyType)type atViewController:(UIViewController *)viewController;

@end

NS_ASSUME_NONNULL_END
