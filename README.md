# GT7 Pro (RMX5010) — Linux 6.18 移植

本仓库分两个包：

- **[01-内核源码](01-内核源码/README.md)** — 16 个子系统补丁 + 121 个新增源码文件，基于 AOSP `android17-6.18`（v6.18.39，HEAD `e08973117`）
- **[02-文档与工具](02-文档与工具/README.md)** — 109 篇技术文档、9 个打包与校验脚本、最小 init 与看门狗源码、DTS overlay

## 快速开始

```bash
git clone https://android.googlesource.com/kernel/common -b android17-6.18 linux-6.18
cd linux-6.18 && git checkout e08973117

# 应用移植
/path/to/01-内核源码/apply.sh "$PWD"

# 编译
make ARCH=arm64 LLVM=1 O=out <your_defconfig>
make -j"$(nproc)" ARCH=arm64 LLVM=1 O=out Image
```

## 当前状态

**已打通**：6.18.39 零报错编译；`fastboot boot` 能进内核并跑到 UFS 阶段；时钟、稳压器、PHY、pinctrl、RPMH、SCM、IOMMU 全部 probe 成功。

**未打通**：`ufs_qcom_icc_init()` 仍返回 `-EPROBE_DEFER`。根因已定位并修复（`sm8750.c` 里 120 处数组下标与全局节点号不一致，导致查表越界），离线建图确认两条 ICC 路径已连通，但还没在真机上确认。

详见 [01-内核源码/README.md](01-内核源码/README.md)。
