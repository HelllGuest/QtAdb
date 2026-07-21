# Architecture Decision Record: Migration Path for QtAdb

## Context

QtAdb is currently a ~9K LOC Qt/C++ GUI application wrapper for `adb`, providing package management, device control, and activation tools. The application is currently Windows-only, primarily due to hard dependencies on `windows.h` and `dbt.h` for USB hotplug detection (`usb_listener.h`). Furthermore, there is significant technical debt, such as an unresolved bug where `adb` stderr output is randomly split across multiple chunks, resulting in false "Unknown Error" dialogs.

We are considering migrating or rewriting the application to achieve three main goals:
1. **Cross-platform support** (Windows, Linux, macOS).
2. **Modernized User Interface**.
3. **Resolve technical debt** (abstracting USB hotplug natively per OS and fixing the stderr chunking bug with proper stream buffering).

A migration roadmap estimated a full rewrite in Rust + egui to take 16-23 weeks for a solo developer, with the Package Manager UI being the most complex, high-risk module.

## Options Considered

### Option 1: Full Rewrite with Rust + `egui`
A complete rewrite replacing C++ with Rust, and Qt Widgets with `egui` (immediate-mode GUI).
*   **Pros:** Single native binary without a webview dependency. Excellent performance. Eliminates C++ memory management concerns. Ecosystem for CLI/process handling (`tokio`) is robust.
*   **Cons:** Immediate-mode GUIs require more manual effort for complex, stateful data layouts (like the Package Manager data tables with filtering/sorting). Building custom OS-specific USB hotplug code in Rust (`udev` on Linux, `windows-rs` on Windows, `IOKit` on macOS) is a non-trivial effort. Throws away 9K lines of working business logic.

### Option 2: Full Rewrite with Rust + Tauri
A complete rewrite using Rust for the backend logic and a web frontend (e.g., React, Vue, Svelte) via Tauri.
*   **Pros:** Mature web ecosystem drastically de-risks the Package Manager module (easy access to advanced data grids like TanStack Table or AG Grid). Beautiful, modern UI is much easier to achieve using web tech. Maintains the safety and concurrency benefits of Rust for the backend adb interactions.
*   **Cons:** Introduces a webview dependency and a Node.js toolchain. Slightly larger application footprint compared to pure native. Still requires rewriting all C++ business logic into Rust and implementing custom platform-specific USB hotplug code.

### Option 3: Incremental Modernization with Qt Quick / QML
Keeping the existing C++ backend (business logic, adb process wrapping) and replacing the legacy Qt Widgets `.ui` files with QML.
*   **Pros:** Minimal blast radius. Retains the existing ~9K lines of C++ business logic (adb command wrapping, permission parsing, state machines). Qt already provides extensive cross-platform abstractions, which may reduce the need for custom OS-specific USB hotplug code. QML offers a highly modern, hardware-accelerated declarative UI. Far less effort than a full rewrite.
*   **Cons:** Does not move the project away from C++. The stderr chunking bug still needs to be solved within the C++ codebase (requires refactoring process handling to buffer streams).

## Analysis & Recommendation

### Evaluating the Motivations
1.  **Cross-platform Support:** All three options achieve this. Rust requires manual platform-specific implementations for USB hotplug. Qt already has significant cross-platform machinery built-in, potentially reducing workload.
2.  **Fixing Technical Debt:** The adb stderr chunking bug is a logic issue that must be fixed regardless of the language — whether by rewriting the process stream buffering in Rust or refactoring the C++ `QProcess` handling. The Windows-only USB hotplug constraint can be solved by either rewriting the layer in Rust per-platform or utilizing Qt's cross-platform modules.
3.  **UI Modernization and the Package Manager Risk:** The Package Manager is the biggest UI risk. Tauri (web tech) is the safest/fastest bet for complex data tables. Qt Quick provides good model/view components and is a strong second. `egui` is capable but requires the most manual layout effort.

### Conclusion

**Final Recommendation: Option 3 (Incremental Modernization with Qt Quick / QML)**

While a full rewrite in Rust (Option 1 or Option 2) is appealing, it carries significant timeline risks (estimated 16-23 weeks solo) and the classic "second-system effect" danger of throwing away ~9K lines of working, production-tested business logic.

By choosing Option 3, we can achieve the primary goals (cross-platform support and a modernized UI) much faster and safer:
1.  **De-risking the rewrite:** We retain the complex C++ state machines, permission parsers, and command wrappers. The "blast radius" is confined entirely to the UI layer.
2.  **Cross-platform for "free":** Qt's cross-platform modules (like `QSerialPort` or `QNetworkInterface`) provide a much easier path to abstracting away the Windows-specific `usb_listener.h` without hand-rolling OS-specific `udev` or `IOKit` implementations.
3.  **Targeted bug fixes:** The `adb` stderr chunking bug can be fixed directly by refactoring the `QProcess` stream buffering logic in the existing C++ codebase, rather than having to rebuild the entire application around a new language's process handling.

### Next Steps
1.  **Scaffold QML:** Begin porting the legacy `.ui` Qt Widgets to a modern QML interface.
2.  **Evaluate USB Hotplug:** Investigate Qt's cross-platform device detection APIs to replace `usb_listener.h`.
3.  **Fix Process Buffering:** Design a stream buffer for the C++ adb process handling to resolve the stderr chunking bug.
