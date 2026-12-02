//
//  CABluetooth.h
//  CorpnPass
//
//  Created by windtersharp on 2019/1/18.
//  Copyright © 2019 Shanghai Electronic Certification Authority Co.,Ltd. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <CoreBluetooth/CoreBluetooth.h>

NS_ASSUME_NONNULL_BEGIN

typedef void(^CACheckBluetoothStatusCompletion)(CBCentralManagerState state);


@interface CABluetooth : NSObject

+ (instancetype)sharedInstance;
- (void)checkBluetoothStatusCompletion:(CACheckBluetoothStatusCompletion)completion;

@end

NS_ASSUME_NONNULL_END
