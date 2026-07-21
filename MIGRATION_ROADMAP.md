# QtAdb → Rust/egui Migration Roadmap

Target stack: Rust, `eframe`/`egui` (UI), `tokio` (async process/IO), `serde` + `toml`/`json` (config), `notify`/`udev` crate (Linux hotplug), `windows-rs` (Windows hotplug), platform `adb` binaries bundled per-OS.

This is a rewrite, not a line-by-line port. Existing `.cpp`/`.h`/`.ui` files are reference material for behavior, not code to carry over.

---

## Phase 0 — Groundwork (1–2 weeks)

- [ ] Stand up new Rust workspace alongside existing Qt tree (`qtadb-rs/` or separate repo) so Qt app keeps building/shipping during migration.
- [ ] Decide bundling model for adb binaries: ship per-OS `platform-tools/` dirs (current approach) vs. download-on-first-run vs. require system `adb` in `$PATH`. Recommend keep bundling, matches current UX promise ("no env config needed").
- [ ] Pick crates:
  - UI: `eframe`, `egui_extras` (tables/scroll areas — needed for permission lists, package lists)
  - Async/process: `tokio`, `tokio::process::Command`
  - USB hotplug: `udev` (Linux), `windows-rs` + `RegisterDeviceNotification` (Windows) — abstract behind a trait
  - Config: `serde`, `toml`
  - i18n: `fluent` or simple `rust-i18n` (need zh-CN + en at minimum, per existing `QtAdb_zh_CN.ts`)
  - Logging: `tracing`
- [ ] Define crate layout:
  ```
  crates/
    qtadb-core/     # adb process wrapper, device state, error parsing
    qtadb-usb/      # platform hotplug trait + impls
    qtadb-ui/       # egui pages
    qtadb-app/      # binary entrypoint
  ```

## Phase 1 — Core adb layer (2–3 weeks)

Maps from: `adbprocess.cpp/h`, `threads/adbthread.cpp/h`.

- [ ] `AdbProcess` wrapper: spawn adb commands async via `tokio::process`, capture stdout/stderr as streams.
- [ ] Error-message reassembly: current README documents adb sometimes splits one logical error across multiple stderr chunks, causing false "Unknown Error" dialogs. Design a buffering/debounce layer (collect stderr for N ms or until process exit before classifying) — a real chance to fix a documented long-standing bug during rewrite, not just replicate it.
- [ ] Device discovery: wrap `adb devices -l`, parse serials/transport state (device/offline/unauthorized/recovery/sideload/bootloader).
- [ ] Device state machine: normal / recovery / sideload / fastboot / offline / unauthorized — drives which UI pages are enabled (maps `monitor.cpp` + `mainwindow.cpp` state handling).
- [ ] Wireless debugging (Android 11+ `adb pair`/`adb connect`) — currently in `mainwindow.cpp`/`welcomepage.cpp`; needs pairing-code UI flow.

## Phase 2 — USB hotplug abstraction (1–2 weeks)

Maps from: `usb_listener.cpp/h` (Windows-only today via `windows.h`/`dbt.h`).

- [ ] Define `trait UsbListener { fn on_change(&mut self, cb: impl Fn(UsbEvent)); }`.
- [ ] Linux impl: `udev` monitor on subsystem `usb`, or poll `adb devices` on a timer as a simpler fallback (lower effort, current Qt app already polls via `monitor.cpp` for CPU/mem — same pattern works for device presence).
- [ ] Windows impl: port existing `RegisterDeviceNotification`/`WM_DEVICECHANGE` logic via `windows-rs`.
- [ ] macOS impl (optional, stretch): `IOKit` notifications, or same polling fallback.
- [ ] Recommend shipping polling fallback first (cross-platform day one), native hotplug as follow-up per OS — decouples "works on Linux" from "USB event push done."

## Phase 3 — App shell & navigation (2 weeks)

Maps from: `mainwindow.cpp/h`, `pagemanager`/`pagemaker.cpp/h`, `pagelistitem`, `indexlistitem`, `basepage`, `sonPages/sonpagebase.cpp/h`, `sonPages/sonpagemanager.cpp/h`, `welcomepage.cpp/h`, `devitem.cpp/h`.

- [ ] Left index/nav list (`indexlistitem`) → egui `SidePanel` with selectable list.
- [ ] Page list/registration (`pagelistitem`, `sonpagemanager`) → simple enum-dispatch or trait-object `Page` list rendered in `CentralPanel`.
- [ ] Welcome/connect screen (`welcomepage`) → device picker + wireless-pairing entry point.
- [ ] Device summary widget (`devitem`) → header bar showing connected device model/serial/state.
- [ ] Notice/toast widget (`noticewidget.cpp/h`) → egui toast/notification pattern (`egui-notify` crate or custom).
- [ ] Animation widget (`animationwidget.cpp/h`) → likely droppable; egui doesn't need custom loading spinners, use built-in `Spinner`.

## Phase 4 — Feature pages, priority order

Group by current `sonPages/` structure, ordered by usage value and complexity (simplest/most-used first):

### 4a. Device Info (low complexity)
`sonPages/devInfo/sp_dpichanger.cpp`, `sonPages/devInfo/sp_wmsize.cpp`
- [ ] Model/resolution/DPI/Android-ID/version/CPU info display
- [ ] DPI + resolution change forms
- [ ] CPU/mem live monitor (`monitor.cpp` → polling `dumpsys` on a `tokio::time::interval`, feed into egui `Plot` or simple gauge via `egui_plot`)

### 4b. Device Control (low-medium complexity)
`sonPages/devControl/sp_devcontrol_power.cpp`, `sonPages/devControl/btnemulator.cpp`
- [ ] Power control buttons (shutdown/reboot/recovery/fastboot)
- [ ] Key emulation grid (nav keys, hardware keys, media keys, system-app launchers) — straightforward button grid + `adb shell input keyevent` calls
- [ ] Custom command runner + "open terminal here" (replace Windows `.bat` with cross-platform terminal-spawn: `x-terminal-emulator`/`gnome-terminal` on Linux, `cmd.exe` on Windows, `Terminal.app` on macOS — needs small platform-dispatch helper)

### 4c. Package Manager (medium-high complexity — biggest module)
`sonPages/apps/sp_installer.cpp`, `sp_packages.cpp`, `sp_permissions.cpp`, `sp_permissiongroups.cpp`, `sp_libraries.cpp`, `sp_features.cpp`, `sp_users.cpp`, `tp_packageprofile.cpp`
- [ ] APK install flow (drag-drop or file picker → `adb install`)
- [ ] Package list with filter/search (`egui_extras::TableBuilder` for the list — this is the heaviest UI component, current Qt uses custom list widgets)
- [ ] Package detail popup/profile (`tp_packageprofile`) — uninstall/disable/enable/clear-data actions, package name/installer/files info
- [ ] Permission list with filter modes (grouped / full / summary / dangerous-only / user-visible-only) — port filter logic from `sp_permissions.cpp`
- [ ] Permission groups list
- [ ] System features list
- [ ] Library list
- [ ] User list + delete-user

### 4d. Activation (medium complexity, data-driven)
`sonPages/activator/sp_activator.cpp`
- [ ] This is largely a data table (app name → activation commands) — good candidate to externalize as a `ron`/`toml`/`json` config file instead of hardcoded C++, making it community-editable without a rebuild (real improvement over current Qt `cfg/name.cfg` approach if that's currently code-embedded).
- [ ] Port the ~13 supported apps' command sets (Brevent, Icebox, StopApp, Shizuku, Taichi, Island, Scene, FPS Monitor+, PermissionDog, Hail, APK Installer Lion, Dhizuku) + BatteryGuru permission-grant flow.

### 4e. Advanced (medium complexity)
`sonPages/advanced/sp_accounts.cpp`, `sp_captive_portal.cpp` (remove "!" icon), `sp_customize_cmd.cpp`, `sp_scales.cpp` (animation scales), `sp_status_bar.cpp`, `sp_vibrate.cpp`
- [ ] Accounts viewer (per-user logged-in accounts)
- [ ] Captive portal / verification-server override with presets (MIUI/EMUI/etc.)
- [ ] Animation duration/transition/window-animation sliders
- [ ] Status bar icon hide/reset + global status/nav bar hide toggle
- [ ] Vibration intensity control

### 4f. Recovery (low complexity, high risk — needs care)
`sonPages/recovery/sp_recovery.cpp`
- [ ] Sideload flow with explicit confirmation dialog (destructive-action pattern — keep or strengthen existing warnings)
- [ ] Progress reporting during sideload (avoid the "main window blocks on large zip" issue mentioned in current README Q&A — do this on a background task with progress channel, not the UI thread)

### 4g. Links/Pay/misc
`sonPages/links.cpp`, `sonPages/pay.cpp`, `sonPages/standardoutputpage.cpp`
- [ ] Links page (static content)
- [ ] Pay/donate page (static content)
- [ ] Standard-output page (generic scrollable command-output view — reusable component, build this early since several other pages likely embed it)

## Phase 5 — Styling & theming (1 week)

Maps from: `styles.qrc`, `.qss` files, `fonts.qrc`, icon `.qrc` files.

- [ ] Recreate visual style as an `egui::Style`/`Visuals` preset (colors, rounding, spacing) instead of QSS.
- [ ] Bundle `LxgwWenKai-Lite` font via `egui::FontDefinitions` (same font already used).
- [ ] Icons: RemixIcon/IconPark are SVG — use `egui_extras::RetainedImage` or an icon-font approach (many RemixIcon SVGs have font-icon builds, cheaper to render in egui than per-SVG rasterization).
- [ ] Dark/light theme toggle (egui supports this natively — arguably easier than current QSS approach).

## Phase 6 — i18n (parallel with Phase 4, ongoing)

- [ ] Extract all UI strings to a translation resource (`fluent` `.ftl` files or simple key-based JSON) covering at minimum zh-CN + en, matching current `QtAdb_zh_CN.ts` coverage.
- [ ] Since PR #1 already translated Qt source comments/strings to English, use that as the English baseline; re-derive zh-CN from git history of the pre-translation source if the `.ts` file is stale.

## Phase 7 — Packaging & distribution (1–2 weeks)

- [ ] Linux: AppImage or `.deb`, bundle `platform-tools-linux` + font + icons alongside binary.
- [ ] Windows: keep existing `platform-tools` (Windadb) bundling, replace `.rc` icon embedding with `winres` crate, drop UAC-manifest cruft unless still needed.
- [ ] macOS (if pursued): `.app` bundle via `cargo-bundle`, `platform-tools-OSX` equivalent.
- [ ] CI: GitHub Actions matrix build (linux/windows/macos) producing release artifacts per tag — bigger upgrade over current manual Qt Creator build process.

## Phase 8 — Parity validation & cutover

- [ ] Feature-parity checklist against README feature list (use `README.en.md` as the spec/checklist directly — every bullet point there is a testable feature).
- [ ] Side-by-side manual test pass: same device, same actions, both apps, diff behavior.
- [ ] Soft-launch new binary as "QtAdb Next"/beta alongside existing releases before deprecating Qt version.
- [ ] Archive Qt codebase (tag, don't delete) once Rust version reaches parity + stability bar.

---

## Suggested ordering summary

1. Phase 0–1 (foundation, adb layer) — nothing else works without this
2. Phase 3 (shell/nav) — need a window to put pages in
3. Phase 4a–4b (device info + control) — smallest, validates whole pipeline end-to-end
4. Phase 2 (USB hotplug, polling fallback first)
5. Phase 4c (package manager) — biggest chunk, budget the most time here
6. Phase 4d–4g (remaining pages) — can parallelize across contributors, low interdependency
7. Phase 5–6 (styling, i18n) — polish once pages exist
8. Phase 7–8 (packaging, cutover)

## Effort estimate (rough, one contributor)

| Phase | Estimate |
|---|---|
| 0–1 (foundation + adb layer) | 3–5 weeks |
| 2 (USB hotplug) | 1–2 weeks |
| 3 (shell/nav) | 2 weeks |
| 4a–4b | 1–2 weeks |
| 4c (package manager) | 3–4 weeks |
| 4d–4g | 3–4 weeks |
| 5–6 (style/i18n) | 1–2 weeks |
| 7–8 (packaging/cutover) | 1–2 weeks |
| **Total** | **~16–23 weeks** solo, less with parallel contributors on 4d–4g |

## Key risks

- **Error-parsing quirk** (adb splitting stderr into chunks) is a known unsolved issue in the current app — don't just replicate it, budget real time to fix via stream buffering (Phase 1).
- **Package manager module (4c)** is the largest single feature area and the most likely to blow the estimate — start it early, not last.
- **USB hotplug** is genuinely platform-specific code with no shared abstraction possible beyond the trait boundary — budget separate time per OS, don't assume Linux effort transfers to Windows.
- Bundling adb binaries per-OS bloats binary/installer size — acceptable given it matches current product promise, but worth confirming still desired before Phase 7.
