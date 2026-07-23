# QtAdb → Qt Quick/QML Migration Roadmap

Target stack: Existing C++ Backend (refactored), Qt Quick / QML (UI), Qt Cross-Platform Modules (`QSerialPort`/`QNetworkInterface` equivalents for hotplug).

This is an incremental modernization, not a full rewrite. The existing `~9K LOC` of C++ business logic will be retained, while legacy `.ui` widgets and Windows-only hotplug code will be replaced.

---

## Phase 0 — Groundwork (1 week)

- [ ] Scaffold QML infrastructure within the existing Qt project (`QtAdb.pro` / CMake if migrating build systems).
- [ ] Ensure QML dependencies are included in the build.
- [ ] Set up a basic `main.qml` window that can be launched alongside or instead of the legacy `QMainWindow` during development.
- [ ] Create a C++ context object to act as the bridge between the existing backend logic and the new QML frontend.

## Phase 1 — Technical Debt & Core Fixes (1–2 weeks)

Maps from: `adbprocess.cpp/h`, `usb_listener.cpp/h`.

- [ ] **Error-message reassembly:** The current app has a known issue where `adb` splits one logical error across multiple stderr chunks, causing false "Unknown Error" dialogs. Refactor the `QProcess` stream handling in `adbprocess.cpp` to introduce a buffering/debounce layer (collect stderr for N ms or until process exit before classifying).
- [ ] **USB hotplug abstraction:** Rip out the hardcoded `windows.h`/`dbt.h` dependency in `usb_listener.cpp/h`. Investigate and implement Qt's cross-platform device detection APIs (e.g., `QDeviceDiscovery` or polling mechanisms used elsewhere in Qt) to enable macOS and Linux support.

## Phase 2 — App shell & navigation (1-2 weeks)

Maps from: `mainwindow.cpp/h`, `pagemanager`/`pagemaker.cpp/h`, `pagelistitem`, `indexlistitem`, `basepage`, `welcomepage.cpp/h`.

- [x] Left index/nav list (`indexlistitem`) → QML `ListView` or `Drawer` component.
- [x] Page routing/registration → basic skeleton in place (`currentPageIndex` drives a placeholder content area); real per-page `Loader` targets land as each page is ported in Phase 3.
- [ ] Welcome/connect screen (`welcomepage`) → Device picker + wireless-pairing entry point ported to QML. (Header device combo box added; wireless-pairing entry point still outstanding.)
- [x] Device summary widget → Header bar in QML showing connected device model/serial/state.
- [x] Expose backend state (device connected, state changes) to QML via `Q_PROPERTY` and signals.

## Phase 3 — Feature pages, priority order

Group by current `sonPages/` structure. Since the backend logic is kept, this phase is strictly about building QML views and wiring them to C++ invokables/properties.

### 3a. Device Info (low complexity)
- [x] Model/resolution/DPI/Android-ID/version/CPU info display in QML (async via `adbThread`, same commands as `pageMaker::createPage_devInfo`).
- [x] DPI + resolution change forms — same commands as `sp_dpiChanger`/`sp_wmsize`.
- [x] CPU/mem live monitor — `thread_monitor` polled every 2s, rendered as `ProgressBar`s in the header (same as `MainWindow::setCurrentDevice`/`slot_update_monitor`).

### 3b. Device Control (low-medium complexity)
- [x] Power control buttons (shutdown/reboot/recovery/fastboot) using QML `Button` components.
- [x] Key emulation grid — `GridLayout` in QML calling `QmlBridge::sendKeyEvent`, same keycodes as `btnEmulator`.
- [ ] Custom command runner + "open terminal here" — lives under Advanced (`sp_customize_cmd`) in the legacy app, not Device Control; deferred to Phase 3e.

### 3c. Package Manager (medium complexity)
- [x] APK install flow — native `FileDialog` (Qt.labs/QtQuick.Dialogs) → `QmlBridge::installApk`, same as `sp_installer`.
- [x] Package list with filter/search — `ListView` driven by `packageList` (`QVariantList`), filters same as `sp_packages` (`pm list packages -e/-d/-s/-3`).
- [x] Package detail popup/profile — QML `Dialog` with enable/disable/clear-data/uninstall, same commands as `tp_packageProfile`.
- [ ] Permission lists, features, libraries, and user lists — `sp_permissions`/`sp_features`/`sp_libraries`/`sp_users` not yet ported.

### 3d. Activation (low complexity, data-driven)
- [ ] Port the activation data table to a QML `ListView`.
- [ ] (Optional improvement) Externalize the activation commands to a `json` config file instead of hardcoded C++.

### 3e. Advanced (medium complexity)
- [ ] Accounts viewer.
- [ ] Captive portal / verification-server override.
- [ ] Animation duration/transition sliders (QML `Slider` components).
- [ ] Status bar icon hide/reset toggles.

### 3f. Recovery (low complexity, high risk)
- [ ] Sideload flow with explicit confirmation dialogs (QML `MessageDialog`).
- [ ] Progress reporting during sideload (ensure background tasks update a QML `ProgressBar` without blocking the UI thread).

### 3g. Links/Pay/misc
- [ ] Static content pages ported to QML.
- [ ] Standard-output page (generic scrollable command-output view — reusable QML component).

## Phase 4 — Styling & theming (1 week)

Maps from: `styles.qrc`, `.qss` files.

- [ ] Replace `.qss` with QML styling (Material style or custom).
- [ ] Ensure `LxgwWenKai-Lite` font is loaded correctly in the QML engine.
- [ ] Migrate SVG icons to be used directly in QML `Image` or `IconImage` components.
- [ ] Implement a Dark/Light theme toggle natively in QML.

## Phase 5 — Packaging & distribution (1 week)

- [ ] Linux: AppImage or `.deb`, bundle `platform-tools-linux` + font + icons alongside binary.
- [ ] Windows: Ensure QML dependencies are deployed correctly using `windeployqt`.
- [ ] macOS: `.app` bundle via `macdeployqt`, `platform-tools-OSX` equivalent.
- [ ] CI: Update GitHub Actions matrix build (linux/windows/macos) to handle QML deployment.

## Phase 6 — Parity validation & cutover

- [ ] Feature-parity checklist against README feature list.
- [ ] Soft-launch new QML binary alongside existing releases.
- [ ] Clean up and delete legacy `.ui` files and Qt Widgets dependencies from `QtAdb.pro` once parity is reached.

---

## Suggested ordering summary

1. Phase 0–1 (Foundation, fix stream bug, cross-platform USB)
2. Phase 2 (App shell/nav in QML)
3. Phase 3a–3b (Device info + control)
4. Phase 3c (Package manager — UI only, logic already exists)
5. Phase 3d–3g (Remaining pages)
6. Phase 4 (Styling)
7. Phase 5–6 (Packaging, legacy cleanup)

## Effort estimate (rough, one contributor)

| Phase | Estimate |
|---|---|
| 0–1 (Foundation + Tech Debt Fixes) | 2–3 weeks |
| 2 (App shell) | 1–2 weeks |
| 3a–3b (Info/Control QML) | 1 week |
| 3c (Package manager QML) | 1–2 weeks |
| 3d–3g (Remaining QML) | 1–2 weeks |
| 4 (Styling) | 1 week |
| 5–6 (Packaging/Cutover) | 1 week |
| **Total** | **~8–12 weeks** solo |

*Note: This is significantly faster than the 16-23 week full Rust rewrite estimate, because we are retaining ~9K LOC of backend business logic.*

## Key risks

- **Error-parsing quirk** (adb splitting stderr into chunks) must be fixed in the C++ `QProcess` handling during Phase 1.
- **QML Model/View Binding:** The biggest challenge in Phase 3c (Package Manager) will be properly exposing the existing C++ data structures to QML via `QAbstractTableModel` or similar mechanisms.
