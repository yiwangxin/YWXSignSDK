# YWXSignSDK

医网信医生签名 SDK **4.2.2**。支持 iOS 13.0 及以上 arm64 真机。需要 H5 的 CA 认证支持 iOS 15 及以上。

## CocoaPods 集成

通过 Git 仓库集成时，在 Podfile 中固定发行标签。

```ruby
pod 'YWXSignSDK', :git => 'https://github.com/yiwangxin/YWXSignSDK.git', :tag => '4.2.2'
```

使用 `YWXBjcaSignManager` 时，在相同的 Git 仓库和标签下添加兼容子规格。

```ruby
pod 'YWXSignSDK/YWXBjcaSignSDK', :git => 'https://github.com/yiwangxin/YWXSignSDK.git', :tag => '4.2.2'
```

也可通过 CocoaPods 官方 CDN 集成。

```ruby
source 'https://cdn.cocoapods.org/'
pod 'YWXSignSDK', '= 4.2.2'
```

初始化、接口与最新 Demo 源码见 [iOS SDK 集成文档](https://51szyx.xuqinmin.com/versions/stable-20261124/ios.html)。仓库中的历史 Example 工程对应 [4.1.2](https://github.com/yiwangxin/YWXSignSDK/tree/4.1.2)。

## 许可

本 SDK 以闭源二进制方式分发，适用 [商业许可](LICENSE)。
