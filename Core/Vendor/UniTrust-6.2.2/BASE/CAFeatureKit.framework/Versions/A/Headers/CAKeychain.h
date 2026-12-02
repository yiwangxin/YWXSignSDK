//
//  CAKeychain.h
//  CAYCT
//
//  Created by windtersharp on 2021/3/22.
//  Copyright © 2021 windter@126.com. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface CAKeychain : NSObject

+ (NSError *)saveKeychainWithService:(NSString *)service
                             account:(NSString *)account
                            password:(NSString *)password;

+ (NSError *)deleteWithService:(NSString *)service
                       account:(NSString *)account;

+ (NSError *)queryKeychainWithService:(NSString *)service
                              account:(NSString *)account;

+ (NSError *)updateKeychainWithService:(NSString *)service
                               account:(NSString *)account
                              password:(NSString *)password;

@end

NS_ASSUME_NONNULL_END
