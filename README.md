# CoreCrackBuild

Core 冰学 2.1 优化版 IPA 仓库

## 文件说明

| 文件 | 大小 | 说明 |
|------|------|------|
| `Core冰学2.1优化掉效果.ipa` | 16.5 MB | 已优化掉特效的 IPA 包 |

## GitHub Actions 自动构建

本仓库配置了 GitHub Actions 工作流 (`.github/workflows/build.yml`)，支持：

- **手动触发构建**：在 Actions 页面点击 "Run workflow"
- **自动构建**：推送到 main 分支时自动触发
- **构建产物上传**：IPA 作为 Artifact 保留 30 天
- **可选重签名**：支持 codesign/ldid 重签名

### 使用方法

1. 点击仓库上方 **Actions** 标签
2. 选择 **Build & Sign IPA** 工作流
3. 点击 **Run workflow** → 选择配置 → 运行
4. 构建完成后在 **Artifacts** 下载 IPA

## 本地安装

### 方法一：直接安装
```bash
# 使用 AltStore / Sideloadly / TrollStore 等工具安装 IPA
```

### 方法二：开发者模式 (iOS 16+)
1. 设置 → 隐私与安全性 → 开发者模式 → 开启
2. 使用 Xcode / Apple Configurator 2 安装

## 注意事项

- 此 IPA 为优化版，**已移除特效**，体积更小、运行更流畅
- 仅供学习研究使用，请支持正版
- 安装前请卸载原版 App，避免签名冲突

## 更新日志

### v2.1 优化版
- 移除冗余特效资源
- 优化启动速度
- 降低内存占用
- 修复已知崩溃

---

**免责声明**：本仓库内容仅供技术学习交流，请在下载后 24 小时内删除，勿用于商业用途。如有侵权请联系删除。