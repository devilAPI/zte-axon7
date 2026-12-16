# Handoff: ZTE Axon 7 (A2017G), Nura + LineageOS 24 on mainline Linux

State of 2026-12-15 (22.2 SIM/ICCID fix added to §4b/§5.2; sections 1-3 from
2026-12-08). Written for continuing the work on another PC with Claude Code.
Section 1 is the prompt to paste; the rest is the reference it points to.

## 1. Prompt for Claude Code on the other PC

```
You are continuing the bring-up of the ZTE Axon 7 (A2017G) on mainline
Linux 7.3.1: "Nura" (postmarketOS-based, branch main) and LineageOS 24
(AOSP 17) on the same kernel (branch lineageos-24-mainline). Read
HANDOFF.md in github.com/devilAPI/zte-axon7 (main) first, then
lineageos-24-mainline/PLAN.md on the lineageos-24-mainline branch (the run
table at the end is the history). Set up the checkouts as in HANDOFF.md
section 3. Rules (HANDOFF.md section 2) are binding: no sound or vibration in tests, no
passwords in files or commits, ETAs in every status update, no SLPI
restarts. You are only the coordinator: all coding work goes to opencode
workers as described in HANDOFF.md section 2b and
~/Documents/opencode-setup/README.md. Goal: every driver works on both
systems (2026-11-21: radio HAL, IPA mobile data, NFC, deep sleep,
SELinux, standalone release zips in progress). Work unattended on the phone; the test loop
(ios/tools/los24-run.sh) needs no hands on the phone. Commit with clear
messages; push only when asked.
```

The 22.2 user-release line (4.4 kernel, users' phones) is coordinated from
`main` too: state in HANDOFF.md §4b, open work in §5.2 — the SIM ICCID fix is
built (`lineageos-22.2-20261215` draft, untested on a phone), and the ramoops
ECC kernel patch is in the kernel fork and on the server (2026-12-16); the
`lineageos-22.2-20261216` draft (ICCID fix + ECC) is built and waiting for a
phone test.

## 2. Rules from the owner

- **No sound and no vibration in any phone test, at any time of day** (owner, 2026-11-21; this replaces the old quiet-hours rule). Builds use AXON7_SPEAKER_MUTE=1 (speaker and earpiece amplifiers stay off in the mixer routes). Listening tests go to to-test.md for the owner.
- **Status updates always give ETAs** (build ~25 min incremental, test run
  ~15 min, kernel + image ~35 min).
- **Never commit passwords.** Nura's sudo password comes from the
  environment variable `PMOS_SUDO_PASS`; the Nura SSH password via an
  `SSH_ASKPASS` helper outside the repo. Never send the owner's email address
  to outside services.
- **Never restart the SLPI remoteproc** (sensor DSP) on mainline: stop/start
  never brings it back and the SoC freezes until a forced power-off (runs 24,
  twice). Restarting the ADSP is fine (Nura uses it, see 5.4).
- Unattended LineageOS tests: no human interaction with the phone needed or
  expected. The owner may still use the phone during a hold run.
- Don't `pkill -f <pattern>` from a shell whose own command line contains the
  pattern (it kills itself, exit 143/144).
- Every user-visible Nura change gets a line in the changelog
  (XDA-POST-NURA.md "Changelog", newest date first).
- Push to GitHub once a task is done and its tests pass (owner, 2026-11-21):
  after the privacy/attribution review and merge, push `main` and
  `lineageos-24-mainline`. Do not leave finished, tested work local.
- **`main` is the release branch** (owner, 2026-12-15). The `linux-7.3.8` and
  `port/7.3.8` branches are EXPERIMENTAL ONLY (kernel 7.3.8 porting); never
  base release work on them.
- **22.2 builds run by push** (owner, 2026-12-15): pushing to `main` with a
  change under `lineageos-22.2/**` (not Markdown-only) starts the
  `LineageOS 22.2 zip` workflow on the self-hosted runner; the zip lands in a
  DRAFT release (~4.5 h, run history has the times). No SSH to the build
  server needed for a build; publish the draft release only after testing.

## 2b. How the work is split (coordinator and opencode workers)

- Claude Code is only the coordinator: it plans, writes briefs, starts
  workers, reviews their diffs and merges them. All coding, building and
  testing goes to opencode workers (owner, 2026-11-21). Setup and rules:
  ~/Documents/opencode-setup/README.md (section 'Axon 7 agents'); agent
  files in agents-axon7/ (install.sh puts them in place).
- Models: axon7-worker (hy4-flash-free) and the local Qwen agents are
  unlimited; every other free model (Gemini, beam, DeepSeek, big-pickle,
  ...) is LIMITED and shares one quota with the owner's other projects.
  When a worker stops with 'Free usage limit reached', restart the task on
  another model.
- One worktree per task on the HDD: oc-axon7-worktree NAME [main|los24]
  (branch agent/NAME, ios/ symlinked to the shared checkout). Start with
  oc-start as a tracked background task; panes appear in the tmux session
  opencode-axon7 (not the ios3ds session 'opencode').
- Notifications are the top priority: besides the per-worker task
  notification, a Monitor runs oc-axon7-watch LOGDIR (worker exit, fatal
  errors, 30 min stalls) and is re-armed every time it expires.
- Phones are shared through locks: flock ~/.cache/axon7-phone-SERIAL.lock
  for every test session (main phone 7e15695a, second phone 864463f).
- Before a merge: review the diff (privacy: no IMEI/ESN/MEID, SSIDs or
  MACs in committed logs), commit author stays the owner, Co-Authored-By
  names the model that wrote the change.

## 3. Checkouts, machines, access

| What | Where |
|---|---|
| Main repo | `github.com/devilAPI/zte-axon7`, branch `main` (Nura: `postmarketos/`, docs, XDA posts) |
| LineageOS 24 tree | same repo, branch `lineageos-24-mainline` (dir `lineageos-24-mainline/`: device tree, kernel patches, AOSP patches, scripts, PLAN.md) |
| Test tooling | submodule `ios` = `github.com/devilAPI/ios-sailfish`, branch `axon7` (`tools/axon7-los-test.sh`, `tools/los24-*.sh`) |
| Build server | `root@compiler` (192.168.178.78, home network only: needs the VPN). Builds run as user `build` in tmux session `los24build` |
| Phone | USB: Nura answers on `user@172.16.42.1` (SSH), TWRP and LineageOS on adb |

```
git clone --recurse-submodules https://github.com/devilAPI/zte-axon7.git
cd zte-axon7 && git -C ios checkout axon7
git worktree add ../axon7-los24-wt lineageos-24-mainline   # LOS 24 work happens here
```

Keep the worktree out of /tmp (tmpfs: a reboot wiped it once). Sync the device
tree to the server from the worktree root:
`bash lineageos-24-mainline/scripts/server-sync-device.sh`.

VPN note: if Tailscale is up it routes 192.168.178.0/24 itself and the server
is unreachable; `tailscale down` while working (it was off before).

### Build commands (on the server, as `build`)

```
S=/srv/los24/axon7/repo/lineageos-24-mainline/scripts
# kernel (v7.3.1 + Nura patch series from main + lineageos-24-mainline/kernel/patches) then image:
ssh root@compiler 'su - build -c "tmux new -d -s los24build \"$S/kernel-build.sh all > /srv/los24/logs/kernel.log 2>&1 && AXON7_SPEAKER_MUTE=1 $S/los24-build.sh droid\""'
# image only (device tree / AOSP patch changes):
ssh root@compiler 'su - build -c "tmux new -d -s los24build \"AXON7_SPEAKER_MUTE=1 $S/los24-build.sh droid\""'
```

`los24-build.sh` applies `lineageos-24-mainline/aosp/<project>/*.patch` once,
takes extra `m` targets as arguments (build single modules first to catch
compile errors in ~5 min), logs to `/srv/los24/logs/build-latest.log`
(ends with `build-exit N`). Default GPU stack is Mesa (`AXON7_GPU=mesa`).

### Test loop (from the `ios` checkout, phone in Nura on USB)

```
export PMOS_SUDO_PASS=...          # Nura sudo password, from the owner
export SSH_ASKPASS=~/bin/askpass-nura   # prints the Nura SSH password (outside the repo)
tools/los24-run.sh 29 28           # wait for build 29, fetch as delta of 28, test, restore Nura
LOS_HOLD=600 PROBE=tools/los24-perfprobe.sh tools/los24-run.sh 29 28   # keep LOS up, measure performance
```

`axon7-los-test.sh` flow: Nura saves its boot + boot menu -> TWRP writes
system/vendor (delta), los_boot, a test boot image and a one-shot boot menu
entry -> LineageOS boots, settles (setup wizard), collects logs
(`logs/los24-m1a-N-{run,hw,audio,dmesg,logcat,...}.txt`, screenshot) ->
TWRP restores boot + menu and pulls pstore -> Nura. If LineageOS freezes the
script waits up to 30 min for TWRP/Nura (a forced power-off by the owner lets
it continue). `LOS_RESTORE=1 tools/axon7-los-test.sh research/los24-build-N
los24-m1a-N` from TWRP only restores Nura. Kernel panics/freezes: the next
boot's `/sys/fs/pstore/console-ramoops` holds the frozen boot's log (pull it
in TWRP before anything else boots).

Small NDK tools (built with the server's NDK
`/srv/los24/tools/android-ndk-r30`, binaries in `ios/research/axon7/bin/`,
pushed by the test): `tools/aarec.c` (AAudio capture level), `tools/aaplay.c`
(AAudio tone, AUDIBLE), `tools/sensread.c` (5 sensors through sensorservice),
`tools/planedump.c` (dump the scanned-out DRM planes) in the LOS tree.

## 4. Where things stand (LineageOS 24, 2026-12-08)

The detailed table per area and every phone run (`ios/logs/los24-m1a-N-*`)
are in `lineageos-24-mainline/PLAN.md` §9. As of the last verified runs:

| Area | State |
|---|---|
| Boot | boots to the setup wizard and launcher, SELinux permissive. Plain reboot returns to LineageOS (PON reboot reason cleared). |
| GPU / display | Mesa freedreno FD530 (GLES 3.1), drm_hwcomposer on DPU, minigbm linear; 1440x2560, touch 100 Hz (Nura 0044/0045), backlight linear (0005), QSEED2 scaler (0013). GPU faults fixed by 0008 v2; GPU governor `performance` after boot |
| Audio | AIDL default HAL + mixer routes; speaker/mic work (Vorbis plays). Headphone/earpiece by ear still to do |
| Sensors | all 5 through sensorservice; accelerometer scale fixed (kernel 0063) |
| Wi-Fi / BT | Wi-Fi scans and connects (late-PCIe rescan helper); Bluetooth reaches `State: ON` on every boot (kernel 0021) |
| Modem | online (rmtfs serves a writable EFS shadow under /data, 15/15 boots without MPFS fatals), GNSS service starts. **No SIM ever served**: calls/SMS/data untested |
| Radio / data | own QMI radio HAL (messaging + voice stub), IPA v2.5 data path implemented; without a SIM WDS answers QMI error 70 (mapped to RadioError 40) |
| NFC | PN548 AIDL HAL proven with a test-only shim and `pn5xx-raw`; not enabled in default builds (`AXON7_NFC`) |
| Camera | libcamera + torch HAL; both sensors capture and AE responds. Fingerprint, deep sleep: not done |
| Release zip | stand-alone by default since 2026-11-21; **either partition layout** (stock or community vendor, 2026-12-10) with a 64-bit size check fix; installer harness 15/15; **not installed on a phone yet** |

## 4b. Where things stand (LineageOS 22.2, the user-release line, 2026-12-15)

22.2 is the 4.4-kernel port for users' phones; its tree, build and findings
live in `lineageos-22.2/` on `main` (README.md has the per-report analysis).

| Area | State |
|---|---|
| SIM | Two bugs found and fixed, both in the cuttlefish RIL shim: (1) rild crashed on every GET_SIM_STATUS reply (0001, 2026-12-09 build); (2) the same legacy `RIL_CardStatus_v6` answer carries no `iccid`, so Android 15 never created a subscription — Settings showed no SIM and no PIN prompt even though the card was detected and PIN_REQUIRED was reached (0002, 2026-12-15, commit 51d6e51; built as the `lineageos-22.2-20261215`/`20261216` drafts, untested on a phone). Expected when flashed: SIM entry in Settings ("locked (PIN)" with a PIN prompt for PIN SIMs, registration for PIN-less ones) |
| Reboots | Real and user-correlated (none/microSD/SIM+microSD = stable/frequent/typical); three *different* kernel panic sites captured (binder BUG from system_server, V4L2 oops from the camera daemon, el0 exception via gic_handle_irq) → memory corruption, not one bad driver. All pstore dumps ECC-rotted by the DDR re-init. `kernel-4.4-patches/0039` (ramoops `ecc-size = <16>`) is in the kernel fork since 2026-12-16 (69414c95; the server's fork follows the GitHub fork via the `22.2 kernel fork sync` dispatch workflow), so the zips from 2026-12-16 on should produce readable dumps |
| Headphones | Route switch is fast (~400 ms, AK4490 powered, unmuted, ISL54405 switched) and the stream runs — but silent. Open: ACDB dev 207 lookup fails at the switch (`Failed to fetch the lookup information of the device 000000CF`, `ACDB AFE returned = -19`), every close hits `CMD_EOS failed`; need an on-device speaker-vs-headphones kernel log diff and `/proc/asound/card0/pcm*/sub0/hw_params` during playback |
| Root | Magisk Alpha 31.1 works for the 2026-12-12 reporter; older versions boot-looped |
| Cameras | both work per the 2026-12-12 report |

## 5. Open work, in order

### 5.1 LineageOS 24 stand-alone zip: phone test

Install the CI-built zip on the second phone (needs an old system ROM or
vendor partition as the GPU-zap source, see `ci/release-notes.md`); check the
installer messages, the first start, the `/metadata` on cache, Wi-Fi and the
GPU. Then publish the draft release.

### 5.2 SIM-dependent work (blocks radio, data, camera issues from the 22.2 user report)

Needs a SIM card in the phone (see `to-test.md`): UIM card status, then SMS
(WMS), data (IPA/rmnet settings), calls (q6voice). The 22.2 "SIM not
detected" user report had two layers, both now fixed in the cuttlefish shim
(`lineageos-22.2/port-22.2/aosp/`, applied by `ci/build-zip.sh`): (1) rild
crash-looped on every GET_SIM_STATUS reply (0001, legacy RIL_CardStatus_v6
rejected, then a NULL deref) — confirmed fixed by the 2026-12-12 user logs;
(2) that same v6 answer carries no iccid, and Android 15 builds the
subscription from it, so the detected, PIN-locked SIM never appeared in
Settings and the PIN prompt never showed (0002, the shim now reads EF_ICCID
itself pre-PIN; `tests/test-cuttlefish-iccid.cpp` verifies the logic).
**Pending:** flash the `lineageos-22.2-20261216` draft (ICCID fix + ramoops
ECC, both verified in its build log) → check Settings shows the SIM
(locked/PIN prompt with a PIN SIM, registration with a PIN-less one)
→ then UIM/SMS/data/calls on both 22.2 and LOS 24.

22.2 follow-ups queued behind that build: the ramoops ECC kernel patch
(`kernel-4.4-patches/0039`) is in the fork (69414c95, 2026-12-16) and on the
server — flow for kernel patches: `git am` in the `kernel-4.4/` submodule →
push the fork's `axon7` branch → dispatch the `22.2 kernel fork sync`
workflow (or ssh on the home network) → push the submodule pointer on main
(that push builds the zip); the headphone silence (ACDB 207 lookup
failure at the switch) needs an on-device speaker-vs-headphones kernel log
diff; the reboot pattern (three different panic sites) points at memory
corruption — collect clean pstore dumps first (the ECC patch is in the
2026-12-16 zips), a KASAN debug kernel if it persists.

### 5.3 Other LineageOS 24 items

SELinux enforcing (all domains exist, policy still permissive), deep sleep,
fingerprint (TrustZone), NFC enabled in a real image, owner tests: headphone
plug, notification LED, GNSS fix outdoors, touch keys after setup.

### 5.4 Nura

- r32 (kernel series 0001-0063, `device-zte-axon7` pkgrel 27) is committed; the
  package build needs the owner's sudo (`to-test.md` section A), then a
  boot test on the main phone (Wi-Fi rescan, accelerometer).
- 22.2: monthly updater (`lineageos-22.2/ci/monthly-security-update.sh`) — the
  2026-11 ASB zip was built but not flashed.

## 6. History in one paragraph

LOS 24 reached the setup wizard on 2026-11-11 (run 14b); Mesa + skiagl gave
a clean screen (run 19, 2026-11-12). Through November: audio routes and
capture, sensors (SLPI), touch (156 ms -> 10 ms), backlight, GPU VM faults,
30 fps -> vsync-rate composition, camera, SELinux domains, modem EFS shadow
fix (15/15 boots), mobile-data path, NFC HAL. 2026-11-21 the stand-alone
(stock-layout) zip replaced the multi-boot-only release; 2026-12-08 that
series was rebased onto the current branch, the installer got single-boot
safety and an EXIT-trap clean-up, and a duplicate SELinux type that blocked
the image build was fixed. The 22.2 user-release line: the 2026-11-27
report exposed the rild crash (shim 0001, in the 2026-12-09 build); the
2026-12-12 archive confirmed that fix and exposed the missing-ICCID layer
(shim 0002, 2026-12-15, commit 51d6e51) plus the ECC-rotted panic dumps,
the SD-correlated reboots and the silent-but-configured headphone DAC.
Details and every run: `lineageos-24-mainline/PLAN.md`, the 22.2 side in
`lineageos-22.2/README.md`.
