//
//  YWXSignManager.h
//  YWXSignSDK
//
//  Created by Weipeng Qi on 2021/3/23.
//  Copyright © 2021 Beijing Digital Yixin Technology Co., Ltd. All rights reserved.
//

#import <UIKit/UIKit.h>
#import <YWXSignSDK/YWXSignStatus.h>

NS_ASSUME_NONNULL_BEGIN

@interface YWXSignManager : NSObject

/// 异步导出SDK本地加密日志，完成结果data含path与segmentCount，无需登录或证书。
- (void)exportEncryptedLogsWithCompletion:(nullable YWXCompletion)completion;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/// 单例对象。
+ (instancetype)sharedManager;

/// 获取 SDK 请求使用的本机 deviceId；无需登录、手机号或证书，在调用线程同步回调。
/// 成功 data.deviceId 非空；本地身份不可读取或保存时返回 007x001，不返回未持久化候选值。
- (void)getDeviceIdWithCompletion:(nullable YWXCompletion)completion;

#pragma mark - 初始化

/// SDK 初始化工作
/// @param clientId 厂商id
/// @param environment 环境枚举
- (void)startWithClientId:(NSString *)clientId
              environment:(YWXEnvironment)environment;

/// SDK 初始化工作
/// @param clientId 厂商id
/// @param customURL 环境域名
- (void)startWithClientId:(NSString *)clientId
              customURL:(NSString *)customURL;

/// 设置UI页面的导航栏字体颜色和背景颜色
/// @param navigationBarTintColor 字体颜色
/// @param navigationBarBackgroundColor 背景颜色
- (void)setupUIForNavigationBarTintColor:(UIColor *)navigationBarTintColor
            navigationBarBackgroundColor:(UIColor *)navigationBarBackgroundColor;

/// 基础环境决定逻辑分区；customURL 仅覆盖实际服务地址。
- (BOOL)startWithClientId:(NSString *)clientId environment:(YWXEnvironment)environment customURL:(nullable NSString *)customURL;

/// 设置crossTag，医网信专用
/// @param crossTag crossTag
- (void)setCrossTag:(BOOL)crossTag;


#pragma mark - 证书相关

/// 本地证书是否存在。
@property (nonatomic, readonly, assign) BOOL existsCert;

/// 指定手机号的本地证书是否存在
/// @param phone 手机号
- (BOOL)existsCertWithPhone:(NSString *)phone;

/// 指定子厂商的本地证书是否存在。
/// 仅供内部多厂商 App 使用,外部单厂商客户请使用 existsCert。
/// 实现独立于 userInfo 的 hasServiceCertificate:
/// 下证 / setPin 成功且入参 firmId 非空时把 firmId 记录在持久化集合里,
/// 切换厂商后切回再查,仍能正确返回 YES。clearCert 也会一并清空这个集合。
/// @param firmId 子厂商 id;传 nil / 空始终返回 NO。
- (BOOL)existsCertWithFirmID:(nullable NSString *)firmId;

/// 下载证书
/// @param phone 手机号
/// @param completion 回调
- (void)certDownWithPhone:(NSString *)phone
               completion:(nullable YWXCompletion)completion;

/// 更新证书
/// @param completion 回调
- (void)certUpdateWithCompletion:(nullable YWXCompletion)completion;

/// 重置证书
/// @param completion 回调
- (void)certResetPinWithCompletion:(nullable YWXCompletion)completion;

/// 下载证书
/// @param phone 手机号
/// @param firmId 子厂商id
/// @param completion 回调
- (void)certDownWithPhone:(NSString *)phone
                   firmId:(nullable NSString *)firmId
               completion:(nullable YWXCompletion)completion;

/// 更新证书
/// @param firmId 子厂商id
/// @param completion 回调
- (void)certUpdateWithFirmId:(nullable NSString *)firmId
                  completion:(nullable YWXCompletion)completion;

/// 重置证书
/// @param firmId 子厂商id
/// @param completion 回调
- (void)certResetPinWithFirmId:(nullable NSString *)firmId
                    completion:(nullable YWXCompletion)completion;

/// 打开证书详情
/// @param completion 回调
- (void)showCertDetailWithCompletion:(nullable YWXCompletion)completion;

/// 打开证书详情
/// @param firmId 子厂商id
/// @param completion 回调
- (void)showCertDetailWithFirmId:(nullable NSString *)firmId
                      completion:(nullable YWXCompletion)completion;

/// 移除本地证书。
- (BOOL)clearCert;

/// 获取用户信息。
- (void)requestUserInfoWithCompletion:(nullable YWXCompletion)completion;

#pragma mark - 签章相关

/// 签章图片的 base64 字符串，如果签章不存在则为 nil。(医网信APP专用)
@property (nullable, nonatomic, readonly, copy) NSString *signatureBase64EncodedString;

/// 签章配置
/// @param completion 回调
- (void)drawStampWithCompletion:(nullable YWXCompletion)completion;

/// 批量签章配置(医网信APP专用)
/// @param firmIds 子厂商列表
/// @param completion 回调
- (void)drawStampWithFirmIds:(nullable NSArray<NSString *> *)firmIds
                  completion:(nullable YWXCompletion)completion;

#pragma mark - 签名相关

/// 普通签名接口
/// @param uniqueIdList 签名数据数组
/// @param completion 回调
- (void)signWithUniqueIdList:(NSArray<NSString *> *)uniqueIdList
                  completion:(nullable YWXCompletion)completion;

/// 批量签名。(医网信APP专用)
/// @param uniqueIdList 签名数据的uniqueID数组
/// @param firmId 对应子厂商id
/// @param completion 回调
- (void)signWithFirmId:(NSString *)firmId
          uniqueIdList:(NSArray<NSString *> *)uniqueIdList
            completion:(nullable YWXCompletion)completion;

/// 协同签名（医网信APP专用）
/// @param uniqueIdList 签名数据的uniqueID数组
/// @param completion 回调
- (void)teamSignWithUniqueIdList:(NSArray<NSString *> *)uniqueIdList
                      completion:(nullable YWXCompletion)completion;

/// 开始进行Oauth登录(APP使用)
/// @param uuid 请求的uuid
/// @param grantOpenId 授权人id
/// @param grantUserName 授权人名称
/// @param completion 回调处理
-(void)startOauthLogin:(NSString *)uuid
           grantOpenId:(nullable NSString *)grantOpenId
         grantUserName:(nullable NSString *)grantUserName
            completion:(YWXCompletion)completion;

#pragma mark - 二维码相关

/// 对二维码信息进行识别处理
/// @param qrString 二维码字符串信息
/// @param completion 回调
- (void)qrDisposeWithString:(NSString *)qrString
                 completion:(nullable YWXCompletion)completion;

/// 对二维码信息进行识别处理
/// @param qrString 二维码字符串信息
/// @param isHandleGrantOauth 是否处理授权登录（如果存在授权关系会以错误码的形式抛出）
/// @param completion 回调
- (void)qrDisposeWithString:(NSString *)qrString
         isHandleGrantOauth:(BOOL)isHandleGrantOauth
                 completion:(nullable YWXCompletion)completion;

#pragma mark - 自动签

/// 开启自动签名
/// @param sysTag 开启自动签名的系统标识名（需和服务端保持一致）
/// @param completion 回调
- (void)signForStartSignAutoWithSysTag:(NSString *)sysTag
                            completion:(nullable YWXCompletion)completion;

/// 关闭自动签名
/// @param sysTag 开启自动签名的系统标识名（需和服务端保持一致）
/// @param completion 回调
- (void)stopSignAutoWithSysTag:(NSString *)sysTag
                    completion:(nullable YWXCompletion)completion;


/// 开启自动签名(医网信APP专用)
/// @param firmId 子厂商id
/// @param sysTag 开启自动签名的系统标识名（需和服务端保持一致）
/// @param completion 回调
- (void)signForStartSignAutoWithFirmId:(NSString *)firmId
                                sysTag:(NSString *)sysTag
                            completion:(nullable YWXCompletion)completion;

/// 关闭自动签名(医网信APP专用)
/// @param firmId 子厂商id
/// @param sysTag 开启自动签名的系统标识名（需和服务端保持一致）
/// @param completion 回调
- (void)stopSignAutoWithFirmId:(NSString *)firmId
                        sysTag:(NSString *)sysTag
                    completion:(nullable YWXCompletion)completion;

/// 获取自动签名信息
/// @param completion 回调
- (void)signAutoInfoWithCompletion:(nullable YWXCompletion)completion;

#pragma mark - 免密

/// 开启免密签名
/// @param days 单位天（1-60）
/// @param completion 回调
- (void)keepPinWithDays:(NSInteger)days
             completion:(nullable YWXCompletion)completion;

/// 关闭免密签名。
- (void)clearPin;

/// 当前是否处于免密状态
@property (nonatomic, readonly, assign) BOOL isPinExempt;

#pragma mark - 生物识别设置

/// 查询本地已录入且可认证的类型，不需要手机号、证书或PIN，不弹认证框。
/// 成功data为NSArray<YWXBiometricType>，无可用类型返回空数组；权限和锁定沿既有错误返回。
- (void)getSupportedBiometricTypesWithCompletion:(nullable YWXCompletion)completion;

/// 使用查询返回的原值开启；系统配置改变后失败，不自动切换类型或使用锁屏密码。
- (void)startBiometricAuthenticationForSignWithType:(YWXBiometricType)type
                                      completion:(nullable YWXCompletion)completion;

/// 原有自动选择入口，保持当前维护线兼容调用。
- (void)startBiometricAuthenticationForSignWithCompletion:(nullable YWXCompletion)completion;

/// 关闭生物识别
/// @param completion 回调
- (void)stopBiometricAuthenticationForSignWithCompletion:(nullable YWXCompletion)completion;

/// 签名的  Touch ID / Face ID 是否开启。
@property (nonatomic, readonly, assign) BOOL isBiometricAuthenticationEnabled;

#pragma mark - 授权签名

/// 开启授权签名
/// @param firmId 子厂商id
/// @param grantedUserId 指定授权用户的id
/// @param hours 单位小时
/// @param completion 回调
- (void)grantSignAuthorizationToFirmId:(NSString *)firmId
                         grantedUserId:(NSString *)grantedUserId
                                 hours:(NSInteger)hours
                            completion:(nullable YWXCompletion)completion;

/// 关闭授权签名
/// @param firmId 子厂商id
/// @param grantUniqueId 授权唯一标识id
/// @param completion 回调
- (void)stopGrantSignAuthorizationToFirmId:(NSString *)firmId
                             grantUniqueId:(NSString *)grantUniqueId
                                completion:(nullable YWXCompletion)completion;

#pragma mark - 配置

/// SDK 当前的开发环境。
@property (nonatomic, readonly, assign) YWXEnvironment currentEnvironment;

/// SDK 当前开发环境的 URL 地址。
@property (nonatomic, readonly, copy) NSString *currentEnvironmentURL;

/// 当前版本号。
@property (nonatomic, readonly, copy) NSString *versionString;

/// 当前显示的语言。(医网信APP专用)
@property (nonatomic, readonly, copy) NSString *currentLanguage;

/// 用户的 openID，证书不存在时为 nil。
@property (nullable, nonatomic, readonly, copy) NSString *openId;

/// 修改界面语言(医网信APP专用)
/// @param language 语言字符串 zh-Hans中文en英文
- (void)changePreferredLanguage:(NSString *)language;

/// 展示键盘输入页面
/// @param completion 键盘完成回调
- (void)showPinWindowWithCompletion:(nullable YWXCompletion)completion;

@end

NS_ASSUME_NONNULL_END
