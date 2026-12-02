//
//  CAUDID.h
//  CAYCT
//
//  Created by windtersharp on 2021/3/22.
//  Copyright © 2021 windter@126.com. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface CAUDID : NSObject

+ (NSString *)UDIDWithError:(NSError **)error;

@end

NS_ASSUME_NONNULL_END
