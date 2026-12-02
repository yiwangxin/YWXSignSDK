# 上海 CA 供应商依赖范围

本目录固定保存供应商原始完整包，不依赖工作区其他仓库。它同时包含两类不同范围，不能把完整包
等同于当前每个渠道 14 证书接口的最小运行依赖：

- `UniTrust-6.2.2/`：供应商原始 iOS 6.2.2 目录，目录结构、二进制和 framework 符号链接保持不变。
- `AliyunOSSiOS-2.10.18/`：Apache-2.0 许可的固定源码。`DYRZSDK` 直接引用其
  `OSSClient`、`OSSCustomSignerCredentialProvider`、`OSSPutObjectRequest` 和
  `OSSTaskCompletionSource` 符号，因此它属于供应商完整商品下单/多源实名认证方案的设备链接闭包。

当前 `YWXShanghaiCASupport` 只调用 `UTInterface` 的订单查询、制证、证书管理和签名接口，不调用
`commitCertGoodsOrder` 或 DYRZ。供应商 Demo 的商品下单流程会先执行 DYRZ 多源认证，再提交
`commitCertGoodsOrder`。四个核心二进制 `UniTrust`、`ShecaSecKitService`、`CAFeatureKit` 和
`libscsk` 的未解析符号没有 DYRZ、AFService、EsLiving 或 OSS 引用，并已在不加入这些模块时
完成 arm64/iOS 15.0 链接。因此 OSS 不是当前已使用证书接口的逐项必需依赖；它的上传数据、端点和
鉴权合同仍未知，不得猜测。

## 许可与发布边界

`UniTrust-6.2.2/` 闭包内没有 `LICENSE`、`NOTICE` 或公司商业再分发材料。供应商包存在于私有仓库、
闭包摘要通过以及设备目标可以链接，都不能独立证明商业材料对精确版本与分发范围的适用性，也不据此
推断包含该闭包的 App 在法律上一律禁止分发。既有公司医网信 App 的蒲公英分发授权不因仓内证据缺口
而撤销，但上传前仍应核对商业材料适用性。正式 SDK 或 CocoaPods Pod 发布必须另行取得该次明确授权，
并核对适用的商业再分发材料。Aliyun OSS 目录内的 Apache-2.0 许可只覆盖其自身源码，不覆盖
UniTrust。当前批次仅完成仓内集成和本地验证，没有发布或上传。

当前已使用证书接口的最小链接由 `UniTrust.framework`、`ShecaSecKitService.framework`、
`CAFeatureKit.framework` 和 `libscsk.a` 构成。只有目标产品范围包含供应商商品下单和多源实名
认证时，才需要把 `AFServiceSDK.framework`、`DYRZSDK.framework`、Aliyun OSS 源码以及动态
`EsLivingDetection.framework` 纳入对应方案；该完整方案还要求 Embed & Sign 活体框架并复制
`DYRZConfig.plist` 与 `EsLivingIcon.bundle`。

当前证书接口最小链接需要 `-ObjC`、`libc++`、`libz`、`libresolv`，以及 Foundation、Security、
UIKit、CoreTelephony、AVFoundation、LocalAuthentication、CoreBluetooth、Photos、
SystemConfiguration 系统框架。

完整供应商方案设备链接还需要 `-ObjC`、`libc++`、`libz`、`libresolv`，以及 Foundation、Security、UIKit、
WebKit、CoreTelephony、AVFoundation、Accelerate、CoreGraphics、CoreImage、CoreMedia、
CoreVideo、ImageIO、OpenGLES、QuartzCore、Network、LocalAuthentication、CoreBluetooth、
Photos、SystemConfiguration 系统框架。`AliyunOSSiOS-2.10.18/AliyunOSSSDK/**/*.{h,m,c}`
必须随宿主设备目标编译。

执行 `YWXSignSDK/scripts/verify_shca_cert_interface_link.sh` 可独立校验当前已使用证书接口的最小
arm64/iOS 15.0 链接；执行 `verify_shca_device_link.sh` 则校验供应商完整商品下单/多源实名认证方案
的超集链接，包括 DYRZ、AFService、EsLiving 和 OSS。供应商包没有完整模拟器切片；两项校验都不
代表真实下证、签名、实名或环境联调已经通过。

## 制品与宿主证据边界

`verify_shca_device_link.sh` 只证明完整供应商方案的设备链接超集，不证明这些模块是当前每个渠道 14
证书接口的必需依赖，也不证明宿主已完成动态框架嵌入、代码签名或资源复制。
`package.sh YWXSignSDK Release` 的标准产物只包含四核心闭包，并以
`verify_shca_cert_interface_link.sh --minimal-package` 同时校验精确文件、摘要、架构、符号引用和真实
arm64/iOS 15.0 最小链接。标准 `Core/Vendor/` 不包含 `DYRZSDK`、`AFServiceSDK`、
`EsLivingDetection`、Aliyun OSS 编译输入、`DYRZConfig.plist` 或 `EsLivingIcon.bundle`。

只有目标产品明确包含商品下单/多源实名认证时，才从本源码目录的完整原始 Vendor 组装 full 超集；
该变体必须独立执行 `verify_shca_device_link.sh`，并由宿主证据记录 OSS 实际编译/链接、
`EsLivingDetection.framework` 嵌入与签名状态，以及 `DYRZConfig.plist`、`EsLivingIcon.bundle` 的最终包内
存在性。未签名构建只能证明嵌入，不能宣称 Embed & Sign 已验证。标准与 full 独立验收归档都必须用
manifest 绑定干净 Git SHA、对应供应商清单摘要和持久构建日志；full 归档还需绑定 Aliyun OSS 源码
摘要。`Product/Artifacts/` 中没有 `Core/Vendor/` 的历史 ZIP 不属于上海 CA 集成制品，最终事实以对应
独立归档内的 manifest 和日志为准。
