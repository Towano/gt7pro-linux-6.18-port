# GT7 Pro (RMX5010) — Linux 6.18 移植

Port of the Linux 6.18 kernel to the **realme GT7 Pro (RMX5010)**,
Qualcomm **sm8750** ("sun") platform.

Base tree: AOSP `android17-6.18`, **v6.18.39**, HEAD `e08973117`
(`https://android.googlesource.com/kernel/common`).

## Contents

`01-内核源码/` — 16 subsystem patches against v6.18.39 plus 121 newly
added source files. See [01-内核源码/README.md](01-内核源码/README.md).

## Quick start

```bash
git clone https://android.googlesource.com/kernel/common -b android17-6.18 linux-6.18
cd linux-6.18
git checkout e08973117

/path/to/01-内核源码/apply.sh "$PWD"

make ARCH=arm64 LLVM=1 O=out <your_defconfig>
make -j"$(nproc)" ARCH=arm64 LLVM=1 O=out Image
```

## Status

**Working**: builds clean with LLVM on arm64; `fastboot boot` reaches the
kernel and runs to the UFS stage; clock, regulator, PHY, pinctrl, RPMH, SCM
and IOMMU all probe.

**Open**: `ufs_qcom_icc_init()` still returns `-EPROBE_DEFER` on the interconnect
path. Root cause located and fixed — 120 array indices in
`drivers/interconnect/qcom/sm8750.c` used per-provider small IDs while the DT
`interconnects` phandles use vendor global IDs, so the lookup ran out of
bounds. Offline graph walk confirms both UFS ICC paths are now connected;
hardware confirmation is pending.
