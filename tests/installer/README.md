# PC installer-preflight tests

No phone, no root and no flashing: these tests run updater logic against fake
zips and fake partition tables. They came from `agent/twrp22` (commits
f42b591/d6890eb), with the LineageOS 22.2 vendor requirement removed.

```
python3 tests/installer/test_los22_preflight.py
bash tests/installer/test_los24_preflight.sh
```

- **LineageOS 22.2** (`test_los22_preflight.py`, `los22-releasetools.py`):
  checks that the TrustZone assertion is emitted before writes, that the
  device model is asserted in the device tree (including the A2017U/A2017
  model strings TWRP reports), and that no `vendor` partition assertion was
  reintroduced. `agent/stock22` supports ZTE's
  original layout with no vendor partition, so d6890eb's 0058 "vendor
  partition required" patch and its tests are deliberately not here. The
  fixture mirrors main's releasetools (patch 0020, TZ assertion only); it is
  not a device-tree patch.
- **LineageOS 24** (`test_los24_preflight.sh`, `los24-update-binary`): runs
  the updater script itself with `AXON7_TEST_*` paths pointing at fake sysfs
  and block devices. Checks refusal before any write for unknown device or
  model, wrong or unreadable TrustZone, and missing boot/system/cache.
  Stock-layout cases need `zip` (and `unzip`) installed; it is known not to
  pass in full against the current fixture (the test expects the updater's
  `zip=` value as a file path, but the stand-alone updater reports the
  extracted file inside the zip, so two standalone cases fail).
  **Note:** the fixture (`los24-update-binary`) dates from the old
  developer flavour, which required a vendor partition. The current
  stand-alone installer no longer needs one (a vendor partition is only
  used as the GPU-firmware source when present); it has its own, newer
  harness: `lineageos-24-mainline/ci/test-installer.sh` (13 scenarios,
  including the multi-boot refusal and reinstall-from-cache). Use that one
  for the 24 zip.
