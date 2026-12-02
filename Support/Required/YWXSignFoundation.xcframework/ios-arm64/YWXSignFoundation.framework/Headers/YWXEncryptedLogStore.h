#import <Foundation/Foundation.h>
#import <YWXSignFoundation/YWXDeviceUtils.h>
/** Foundation内部密文存储桥，不向宿主公开日志正文。 */
FOUNDATION_EXPORT void YWXRecordEncryptedLogEvent(NSDictionary *event);
FOUNDATION_EXPORT void YWXExportEncryptedLogs(void (^completion)(NSDictionary *result, NSError *error));

static inline void YWXEncryptedTrace(NSString *format, ...) NS_FORMAT_FUNCTION(1,2);
static inline void YWXEncryptedTrace(NSString *format, ...) {
    @try { va_list args; va_start(args, format); NSString *text = [[NSString alloc] initWithFormat:format arguments:args]; va_end(args);
        YWXRecordEncryptedLogEvent(@{ @"eventId": NSUUID.UUID.UUIDString,
            @"timestamp": @((long long)(NSDate.date.timeIntervalSince1970 * 1000)), @"kind": @"console", @"source": @"sdk", @"sdkVersion": [YWXDeviceUtils getSDKVersion], @"message": text ?: @"" }); }
    @catch (__unused NSException *failure) {}
}

static inline void YWXEncryptedFailure(NSString *message) {
    YWXRecordEncryptedLogEvent(@{ @"kind": @"exception", @"source": @"sdk",
        @"sdkVersion": [YWXDeviceUtils getSDKVersion], @"message": message ?: @"" });
}
