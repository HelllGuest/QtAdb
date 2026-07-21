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

**The recommended path depends on the true primary driver of the project:**

**Recommendation A: If the primary goal is a practical, lower-risk path to cross-platform and a modern UI.**
*   **Go with Option 3 (Qt Quick/QML).** Throwing away 9K lines of working C++ business logic is a massive undertaking with a high risk of introducing regressions. Modernizing the UI with QML gives the visual overhaul desired, and Qt's built-in tools handle cross-platform constraints effectively. The stderr chunking bug can be addressed by refactoring the specific C++ component rather than rewriting the world.

**Recommendation B: If the primary goal is to escape C++, embrace Rust, and a full rewrite is genuinely desired despite the 16-23 week solo cost.**
*   **Go with Option 2 (Rust + Tauri).** Since the Package Manager is a massive, complex data table that presents a timeline risk, leveraging a web frontend ecosystem (React/Vue + robust table libraries) de-risks the hardest UI chunk significantly compared to `egui`. It perfectly balances Rust's safe, robust backend capability (which is great for process spawning and adb handling) with the speed of web-based UI development.

**Recommendation C: If avoiding webviews and having a pure native, single-binary Rust app is the absolute highest priority.**
*   **Go with Option 1 (Rust + egui).** This is the path outlined in `MIGRATION_ROADMAP.md`. Be prepared for a higher effort level in UI layout for the Package Manager and writing platform-specific USB hotplug traits.

### Next Steps (Once a Recommendation is Chosen)
*   **If Qt Quick:** Begin scaffolding QML, evaluate Qt's cross-platform device detection vs `usb_listener.h`, and design a stream buffer for C++ adb process handling to fix the stderr chunking bug.
*   **If Rust (Tauri or egui):** Begin Phase 0 (Workspace setup, deciding adb binary bundling strategy, and crate layout).
