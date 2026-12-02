//
//  UTInterface.h
//  UniTrust
//
//  Created by windtersharp on 2022/12/12.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

#define UT_SUCCESS_CODE 0                        // 成功
#define UT_PARAMETERS_ERROR_CODE 50000           // 参数错误
#define UT_AUTH_ERROR_CODE 50001                 // 认证结果错误
#define UT_ORDER_INFO_ERROR_CODE 50002           // 订单信息错误
#define UT_DIRTY_DATA_ERROR_CODE 50003           // 接口调用产生脏数据
#define UT_ALG_TYPE_ERROR_CODE 50004             // 算法类型错误
#define UT_QR_TYPE_ERROR_CODE 50005              // 不支持的二维码类型
#define UT_SCAN_CALLBACK_ERROR_CODE 50006        // 扫码回调错误
#define UT_CERT_NON_ERROR_CODE 50007             // 证书不存在
#define UT_SEAL_PIC_ERROR_CODE 50008             // 获取印章图片为空
#define UT_DATA_TYPE_ERROR_CODE 50009            // 数据类型不匹配



@interface UTInterface : NSObject

+ (instancetype)sharedInstance;

+ (NSString *)SDKVersion;

- (void)setEnvWithParameters:(NSDictionary *)parameters
                  completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)loginWithParameters:(NSDictionary *)parameters
                 completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

@end


@interface UTInterface(Cert)

#pragma mark - 证书商品订单

- (void)getCertGoodsListWithParameters:(NSDictionary *)parameters
                            completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)commitCertGoodsOrderWithParameters:(NSDictionary *)parameters
                                completion:(void(^)(NSInteger code, NSString *msg,  id data))completion;

- (void)getOrderListWithParameters:(NSDictionary *)parameters
                        completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

#pragma mark - 证书管理

- (void)applyMakeCertWithParameters:(NSDictionary *)parameters
                         completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)delayCertWithParameters:(NSDictionary *)parameters
                     completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)modifyCertWithParameters:(NSDictionary *)parameters
                      completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)revokeCertWithParameters:(NSDictionary *)parameters
                      completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)restoreCertWithParameters:(NSDictionary *)parameters
                       completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)addCertGrantWithParameters:(NSDictionary *)parameters
                        completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)revokeCertGrantWithParameters:(NSDictionary *)parameters
                           completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)transferCertAdminWithParameters:(nullable NSDictionary *)parameters
                             completion:(void(^)(NSInteger code, NSString *msg, id data))completion;
    
#pragma mark - 证书获取

- (void)getRemoteCertListWithParameters:(nullable NSDictionary *)parameters
                             completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)getGrantCertListWithParameters:(NSDictionary *)parameters
                            completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)getBeGrantedCertListCompletion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)getLocalCertListWithParameters:(nullable NSDictionary *)parameters
                            completion:(void(^)(NSInteger code, NSString *msg, id data))completion;


#pragma mark - 证书工具

- (void)changePinWithParameters:(NSDictionary *)parameters
                     completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)resetPinWithParameters:(NSDictionary *)parameters
                    completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)verifyCertWithParameters:(NSDictionary *)parameters
                      completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)getCertItemWithParameters:(NSDictionary *)parameters
                       completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)getCertExtensionWithParameters:(NSDictionary *)parameters
                            completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)deleteLocalCertWithParameters:(NSDictionary *)parameters
                           completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)verifyPinWithParameters:(NSDictionary *)parameters
                     completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

#pragma mark - 证书应用

- (void)signDataWithParameters:(NSDictionary *)parameters
                    completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)verifySignatureWithParameters:(NSDictionary *)parameters
                           completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)encodeEnveloperWithParameters:(NSDictionary *)parameters
                           completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)decodeEnveloperWithParameters:(NSDictionary *)parameters
                           completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)getQRContentWithParameters:(NSDictionary *)parameters
                        completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)scanWithParameters:(NSDictionary *)parameters
                completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

@end

@interface UTInterface (Seal)

#pragma mark - 印章管理

- (void)applySealWithParameters:(NSDictionary *)parameters
                     completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)takeSealWithParameters:(NSDictionary *)parameters
                    completion:(void(^)(NSInteger code, NSString *msg,  id data))completion;

- (void)revokeSealWithParameters:(NSDictionary *)parameters
                      completion:(void(^)(NSInteger code, NSString *msg,  id data))completion;

- (void)addSealGrantWithParameters:(NSDictionary *)parameters
                        completion:(void(^)(NSInteger code, NSString *msg, NSDictionary *data))completion;

- (void)revokeSealGrantWithParameters:(NSDictionary *)parameters
                     completion:(void(^)(NSInteger code, NSString *msg, NSDictionary *data))completion;

- (void)takeGrantedSealWithParameters:(NSDictionary *)parameters
                           completion:(void(^)(NSInteger code, NSString *msg, NSDictionary *data))completion;

#pragma mark - 印章获取

- (void)getSealListWithParameters:(NSDictionary *)parameters
                      completion:(void(^)(NSInteger code, NSString *msg,  id data))completion;


- (void)getSealInfoWithParameters:(NSDictionary *)parameters
                      completion:(void(^)(NSInteger code, NSString *msg,  id data))completion;

- (void)getGrantSealListWithParameters:(NSDictionary *)parameters
                            completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

- (void)getBeGrantedSealListWithParameters:(nullable NSDictionary *)parameters
                                completion:(void(^)(NSInteger code, NSString *msg, id data))completion;

@end



NS_ASSUME_NONNULL_END
