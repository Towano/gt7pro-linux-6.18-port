# GT7 Pro (RMX5010) — Linux 6.18 port

Port of the Linux 6.18 kernel to the **realme GT7 Pro (RMX5010)**, Qualcomm
**sm8750** ("sun") platform.

Base tree: AOSP `android17-6.18`, **v6.18.39**, HEAD `e08973117`
(`https://android.googlesource.com/kernel/common`).

This repository contains **kernel source changes only**: 16 subsystem patches
against the base tree plus 121 newly added source files.

---

## Contents

```
patches/        16 patches against v6.18.39 (apply in numeric order)
new-files/      121 new source files, paths relative to the kernel tree root
new-files.txt   manifest of the above
patches.sha256  checksums
apply.sh        one-shot installer
```

---

## Usage

```bash
# 1. get a clean base tree
git clone https://android.googlesource.com/kernel/common -b android17-6.18 linux-6.18
cd linux-6.18
git checkout e08973117

# 2. install this port
/path/to/this/repo/apply.sh "$PWD"

# 3. build
make ARCH=arm64 LLVM=1 O=out <your_defconfig>
make -j"$(nproc)" ARCH=arm64 LLVM=1 O=out Image
```

`apply.sh` copies `new-files/` first, then applies the patches, and reports
which ones failed. Order matters: `01-构建与Kconfig` is the foundation.

---

## Patch list

| Patch | Files | Lines | Area |
|---|---:|---:|---|
| `01-构建与Kconfig` | 6 | 128 | `Kconfig.ext`, `drivers/Kconfig`, `drivers/Makefile` (**link order of `phy/` and `ufs/`**), `init/Kconfig`, `init/Makefile`, `usr/Kconfig` |
| `02-时钟驱动` | 13 | 888 | clk framework extensions (`clk-branch`, `clk-regmap`, `clk-rcg`, `common`, `gdsc`), `clk-rpmh` (**adds `RPMH_CXO_PAD_CLK` 27–30**), `qcom,rpmh.h` |
| `03-稳压器` | 2 | 30 | `drivers/regulator` Kconfig/Makefile hooks |
| `04-互连ICC` | 3 | 558 | `interconnect/core.c`, `qcom/icc-rpmh.c` (initcall → `device_initcall`), `qcom/sm8750.c` (**66 slave IDs renumbered to 512+, 120 array indices realigned**) |
| `05-UFS` | 7 | 355 | `ufshcd.c`, `ufs-qcom.c/.h`, `ufshcd-pltfrm.c/.h`, host Kconfig/Makefile |
| `06-PHY` | 1 | 23 | `phy-qcom-qmp-ufs.c` |
| `07-USB` | 4 | 50 | `drivers/usb` and `drivers/usb/phy` Kconfig/Makefile hooks |
| `08-PINCTRL` | 3 | 104 | `pinctrl-msm.c`, `pinctrl-sm8750.c`, Kconfig |
| `09-RPMH与SMEM` | 6 | 198 | `rpmh-rsc.c`, `rpmh.c`, `rpmh-internal.h`, `llcc-qcom.c`, Kconfig/Makefile |
| `10-SCM与PSCI` | 5 | 405 | `qcom_scm.c/.h`, `psci.c`, `firmware/qcom` Kconfig |
| `11-IOMMU` | 2 | 32 | `arm-smmu.c`, `arm-smmu-qcom.c` |
| `12-设备模型` | 5 | 103 | `base/core.c`, `base/dd.c`, `base/pinctrl.c`, `base/platform.c`, `of/platform.c` |
| `13-WALT` | 3 | 72 | `include/linux/sched.h`, `kernel/sched/Makefile`, `kernel/sched/sched.h` |
| `14-其他内核` | 9 | 311 | `arch/arm64/kernel/setup.c`, `auditsc.c`, `module/main.c`, `panic.c`, `printk.c`, `memcontrol.c`, `initramfs.c`, `main.c` |
| `15-看门狗` | 2 | 24 | `drivers/watchdog` Kconfig/Makefile hooks |
| `16-内核Makefile` | 1 | 7 | `kernel/Makefile`: `obj-y += lunar/` |

All 16 verified with `git apply --check` and a real apply against
`e08973117`; the resulting tree builds clean.

---

## New files (121)

| Directory | Files | What |
|---|---:|---|
| `kernel/sched/walt/` | 35 | WALT scheduler |
| `drivers/clk/qcom/` | 22 | sun platform clock controllers (`gcc-sun`, `camcc-sun`, `dispcc-sun`, `videocc-sun`, `gpucc-sun`, `evacc-sun`, `tcsrcc-sun`, `cambistmclkcc-sun`, `debugcc-sun`), `gdsc-regulator.c`, `vdd-class` |
| `include/linux/` | 14 | `clk/qcom.h`, `sched/walt.h`, `usb/repeater.h`, `usb/dwc3-msm.h`, `regulator/*`, `memory_monitor.h`, … |
| `drivers/ufs/host/` | 11 | `ufsfeature`, `ufshid`, `ufsringbuf`, `ufstw`, `ufshcd-crypto-qti` |
| `include/dt-bindings/` | 10 | clock controller DT bindings + `rpmh-regulator-levels.h` |
| `drivers/usb/` | 7 | `phy-msm-m31-eusb2.c`, `phy-msm-snps-eusb2.c`, `phy-msm-ssusb-qmp.c`, `repeater/` |
| `drivers/soc/qcom/` | 6 | `crm.c`, `crm-v2.c`, `qcom_dynamic_ramoops.c`, `qti_pmic_glink_shim.c`, `debug_symbol*` |
| `kernel/lunar/` | 5 | `Kconfig`, `Makefile`, `module_layer/` |
| `drivers/regulator/` | 2 | `rpmh-regulator.c`, `proxy-consumer.c` |
| `include/soc/` | 4 | `qcom/crm.h`, `qcom/minidump.h`, `qcom/of_common.h`, `oplus/dft/olc.h` |
| misc | 5 | `drivers/watchdog/ghwdt_pet.c`, `init/lunar_log.c`, `include/ufs/ufshcd-crypto-qti.h`, `include/uapi/linux/qg.h`, `include/trace/hooks/midas_dev.h` |

---

## Status

**Working**
- Builds clean with LLVM on arm64 (v6.18.39)
- `fastboot boot` reaches kernel and runs to the UFS stage
- Clock, regulator, PHY, pinctrl, RPMH, SCM and IOMMU all probe

**Open**
- `ufs_qcom_icc_init()` still returns `-EPROBE_DEFER` on the interconnect path.

  Root cause found: the 14 node tables in `sm8750.c` indexed their arrays with
  per-provider small IDs (0-based within each provider), while the DT
  `interconnects` phandles use the vendor's global IDs (UFS uses 52 / 513 / 2 / 544).
  Looking up 52 hit `aggre1_noc_nodes`, which has only 7 slots — out of bounds —
  and `of_icc_get_from_provider()` collapses every failure into `-EPROBE_DEFER`.
  Fixed by realigning 120 array indices to the global IDs; an offline graph walk
  confirms both UFS paths are now connected:

  ```
  ufs-ddr:  52 -> 548 -> 8 -> 552 -> 28 -> 553 -> 3 -> 513
  cpu-ufs:  2 -> 551 -> 14 -> 562 -> 35 -> 544
  ```

  Not yet confirmed on hardware: the encoded-delay probe measured 38.97 s
  against a 28.46 s no-probe baseline (+10.5 s), which is below the shortest
  failure encoding (25 s), so no failure branch fired — but the 15 s success
  encoding has not been run.

**Next**
1. Confirm the ICC paths resolve on hardware
2. Continue past `ufshcd_link_startup` / `verify_dev_init`
3. Get a log channel that does not depend on UFS

---

## Notes

- Requires a base tree at `e08973117`. Other 6.18.x point releases will mostly
  apply but may need `git apply -3`.
- `02-时钟驱动` and `05-UFS` add a trailing blank line at EOF; harmless, but
  `git apply` will print a whitespace warning.
