# mib2-cluster-probe

**Read-only** QNX probes that check whether the instrument-cluster image of a VW **MIB2** head unit can be captured — so turn-by-turn navigation ([GaPeS](https://gapes.cz)) can be rendered into the **800×480 cluster map area**.

First target: **Passat B8, Harman MHI2_ER_VWG13_K4525 / MU1367**. Builds on [OneB1t/VcMOSTRenderMqb](https://github.com/OneB1t/VcMOSTRenderMqb).

## Safety

Both probes **only read**. They install nothing, change nothing, and **leave no trace after a radio restart**. Any write/deploy is deliberately blocked until backup + restore are proven on a bench, so this step cannot brick anything.

## Probe 1 — `sonda-1-shell.sh`

Reports the QNX version, graphics libraries (Screen / GF / EGL…), whether `libscreen` exposes `screen_read_display` / `screen_read_window`, running graphics processes and devices.

```
ksh /fs/sda0/sonda-1-shell.sh      # -> /fs/sda0/sonda-1.txt
```

## Probe 2 — `sonda-2-snimek.c`

Tries one screenshot of each display via `screen_read_display`. If it will not compile (no Screen API in the SDK), **that error is itself the answer**.

```
qcc -Vgcc_ntoarmv7le -o sonda-2-snimek sonda-2-snimek.c -lscreen
/fs/sda0/sonda-2-snimek            # -> /fs/sda0/snimek-<n>.ppm
```

## What to send back

`sonda-1.txt`, the `.ppm` (or the compile error), and your unit's part number / firmware. We are especially interested whether the capture includes the **CarPlay / Android Auto / video layer** (that tells us whether a rear-camera mirror is even feasible).

Thanks! — GaPeS
