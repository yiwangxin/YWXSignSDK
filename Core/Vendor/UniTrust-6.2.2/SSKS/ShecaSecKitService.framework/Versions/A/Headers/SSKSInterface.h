//
//  SSKSInterface.h
//  SSKSService
//
//  Created by windtersharp on 2021/4/23.
//  Copyright © 2021 windter@126.com. All rights reserved.
//

#import <Foundation/Foundation.h>

#define  SSKS_SECKIT_INIT_ERROR   40000

#define  SSKS_GEN_KEYPAIR_ERROR   40001
#define  SSKS_PIN_ERROR           40002
#define  SSKS_GEN_CSR_ERROR       40003

#define  SSKS_SIGN_ERROR   40004
#define  SSKS_VERIFY_SIGN_ERROR   40005

#define  SSKS_ENCRYPT_ERROR   40006
#define  SSKS_DECRYPT_ERROR   40007

#define  SSKS_VERIFY_CERT_ERROR   40008

#define  SSKS_PARAMS_ERROR      41000
#define  SSKS_SAVE_DATA_ERROR   41001
#define  SSKS_READ_DATA_ERROR   41002

typedef void(^SSKSLogger)(NSString * _Nonnull logInfo);

typedef NS_ENUM(NSInteger, SSKSAlgorithmType) {
    SSKSAlgorithmTypeRSA = 1,
    SSKSAlgorithmTypeSM2 = 2,
};

typedef NS_ENUM(NSInteger, SSKSHashAlgorithmId) {
    SSKSHashAlgorithmIdNone = 0,
    SSKSHashAlgorithmIdSM3 = 1,
    SSKSHashAlgorithmIdSHA1 = 2,
    SSKSHashAlgorithmIdSHA256 = 4,
    SSKSHashAlgorithmIdMD5 = 16,
};

typedef NS_ENUM(NSInteger, SSKSCertItemNo) {
    SSKSCertItemNoVERSION = 1,
    SSKSCertItemNoSN = 2,
    SSKSCertItemNoSignAlgo = 3,
    SSKSCertItemNoIssuerC = 4,
    SSKSCertItemNoIssuerO = 5,
    SSKSCertItemNoIssuerOU = 6,
    SSKSCertItemNoIssuerST = 7,
    SSKSCertItemNoIssuerCN = 8,
    SSKSCertItemNoIssuerL = 9,
    SSKSCertItemNoIssuerE = 10,
    SSKSCertItemNoNotBefore = 11,
    SSKSCertItemNoNotAfter = 12,
    SSKSCertItemNoSubjectC = 13,
    SSKSCertItemNoSubjectO = 14,
    SSKSCertItemNoSubjectOU = 15,
    SSKSCertItemNoSubjectST = 16,
    SSKSCertItemNoSubjectCN = 17,
    SSKSCertItemNoSubjectL = 18,
    SSKSCertItemNoSubjectE = 19
};

typedef NS_ENUM(NSInteger, SSKSCertVerifyMode) {
    SSKSCertVerifyModeNormal = 0,
    SSKSCertVerifyModeWithCrl = 1,
    SSKSCertVerifyModeWithOcsp = 8
};


NS_ASSUME_NONNULL_BEGIN

// SDK读取证书信息中的key
FOUNDATION_EXTERN NSString const *SSKSSignCertKey;
FOUNDATION_EXTERN NSString const *SSKSEncryptCertKey;
FOUNDATION_EXTERN NSString const *SSKSContainerIdKey;
FOUNDATION_EXTERN NSString const *SSKSUserInfoKey;

@interface SSKSInterface : NSObject

// 指定初始化方法
+ (instancetype)sharedInstance;

// 版本信息
+ (NSString *)SDKVersion;

// 环境地址/业务域/日志
- (void)setCustomEnvUrl:(NSString *)url domain:(nullable NSString*)domain logger:(nullable SSKSLogger)logger;

// 生成P10
- (NSString *)generateP10WithPin:(NSString *)pin commonName:(NSString *)commonName algorithmType:(SSKSAlgorithmType)algorithmType containerId:(NSString *_Nullable * _Nonnull)containerId error:(NSError **)error;

// 验证PIN
- (BOOL)verifyPin:(NSString *)pin containerId:(NSString *)containerId error:(NSError **)error;

// 修改PIN：适用于 ①调用SDK存储方法存储加密秘钥 和 ②没有加密秘钥的情况
- (BOOL)changePin:(NSString *)pin toNewPin:(NSString *)newPin containerId:(NSString *)containerId hasEncryptKey:(BOOL)hasEncryptKey isCoordinateEncryptKey:(BOOL)isCoordinateEncryptKey error:(NSError **)error;

// 修改PIN：适用于自定义存储加密秘钥, 在修改密码后返回新的加密秘钥，业务方需要更新存储新的加密秘钥
- (NSString *)changePin:(NSString *)pin toNewPin:(NSString *)newPin containerId:(NSString *)containerId encryptKey:(NSString *)encryptKey isCoordinateEncryptKey:(BOOL)isCoordinateEncryptKey error:(NSError **)error;

// 重置PIN：适用于 ①调用SDK存储方法存储加密秘钥 和 ②没有加密秘钥的情况
- (BOOL)resetToNewPin:(NSString *)newPin containerId:(NSString *)containerId  hasEncryptKey:(BOOL)hasEncryptKey isCoordinateEncryptKey:(BOOL)isCoordinateEncryptKey error:(NSError **)error;

// 重置PIN：适用于自定义存储加密秘钥, 在修改密码后返回新的加密秘钥，业务方需要更新存储新的加密秘钥
- (NSString *)resetToNewPin:(NSString *)newPin containerId:(NSString *)containerId  encryptKey:(NSString *)encryptKey isCoordinateEncryptKey:(BOOL)isCoordinateEncryptKey error:(NSError **)error;

// 获取PIN
- (NSString *)getPinWithContainerId:(NSString *)containerId error:(NSError **)error;

// 签名数据：
- (NSString *)signRawData:(NSData *)rawData pin:(NSString *)pin containerId:(NSString *)containerId algorithmType:(SSKSAlgorithmType)algorithmType error:(NSError **)error;
// 签名数据RFC5652：当签名摘要时，设置为1。正常摘要签名时可不传或设置为0
- (NSString *)signRawDataForRFC5652Format:(NSData *)rawData pin:(NSString *)pin containerId:(NSString *)containerId algorithmType:(SSKSAlgorithmType)algorithmType cert:(NSString *)cert signHash:(NSString *)signHash  error:(NSError **)error;

// 验证签名: 不支持RFC5652
- (BOOL)verifySignature:(NSData *)signature  byCert:(NSString *)cert rawData:(NSData *)rawData algId:(SSKSHashAlgorithmId)algId error:(NSError **)error;

// 加密数据: 不支持RFC5652
- (NSString *)encodeEnveloperWithRawData:(NSData *)rawData encryptCert:(NSString *)encryptCert error:(NSError **)error;

// 解密数据
- (NSString *)decodeEnveloperWithCipher:(NSData *)cipher containerId:(NSString *)containerId pin:(NSString *)pin isCoordinateEncryptKey:(BOOL)isCoordinateEncryptKey  error:(NSError **)error;
// 解密数据RFC5652
- (NSString *)decodeRFC5652EnveloperWithCipher:(NSData *)cipher containerId:(NSString *)containerId pin:(NSString *)pin isCoordinateEncryptKey:(BOOL)isCoordinateEncryptKey  error:(NSError **)error;


@end


@interface SSKSInterface (Util)

// 证书基本项
+ (NSString *)certItemWithCert:(NSString *)cert itemNo:(SSKSCertItemNo)itemNo error:(NSError **)error;

// 证书扩展项
+ (NSString *)certExtensionWithCert:(NSString *)cert oid:(NSString *)oid error:(NSError **)error;

// 验证证书
+ (BOOL)verifyCert:(NSString *)cert byCertChain:(NSString *)certChain mode:(SSKSCertVerifyMode)mode error:(NSError **)error;


@end


@interface SSKSInterface (Storage)

// 保存签名证书、加密证书、加密key（注意有些项目SM2算法不是协同的加密key，v1.3.3之前的版本不支持协同加密key，版本v1.4 - v1.6.4期间更改为协同加密key，版本v1.6.5 协同和非协同加密key都做了兼容）
+ (BOOL)saveSignCert:(NSString *)signCert encryptCert:(nullable NSString *)encryptCert encryptKey:(nullable NSString *)encryptKey containerId:(NSString *)containerId userInfo:(nullable NSDictionary *)userInfo isCoordinateEncryptKey:(BOOL)isCoordinateEncryptKey error:(NSError **)error;

// 读取证书
+ (NSDictionary *)readCertWithContainerId:(NSString *)containerId  error:(NSError **)error;

// 读取所有证书
+ (NSArray *)readAllCerts;

// 删除证书
+ (BOOL)deleteCertWithContainerId:(NSString *)containerId  error:(NSError **)error;

@end


NS_ASSUME_NONNULL_END
