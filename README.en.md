<div align=center><img src="https://blog-lappland.oss-cn-hangzhou.aliyuncs.com/logo-256.png"></div>

# QtAdb

[中文](README.md) | English

QtAdb is an Android tool collection built on [Qt](https://www.qt.io/).

[Official website](https://lapplandsp.github.io/QtAdb-Pages/)

## 🧑‍💻 Purpose

[Android Debug Bridge (adb)](https://developer.android.google.cn/studio/command-line/adb?hl=zh-cn) is a versatile command-line tool that lets developers communicate with a device. adb commands can perform various device operations (such as installing and debugging apps) and provide access to a Unix shell for running commands on the device.

adb greatly expands what you can do with an Android system, and a huge range of command usages has emerged from it. Non-developer Android enthusiasts also frequently run adb commands to improve their experience.

But because adb involves environment setup, terminal usage, and similar steps, it can be confusing for people unfamiliar with it; remembering command-line arguments is also a headache for those who don't use them often. So there's real demand for a one-click, GUI tool with the environment already built in.

## 🔩 Features

- QtAdb comes with a **built-in adb environment** and configures itself at runtime, so users don't need to worry about environment variables. Details of the wrapped commands are explained below.

- Supports the Android subsystem on Windows 11 (**WSA**). *Can only connect to WSA while WSA is running.*

- Supports **wireless debugging** on Android R (11) and above.

- Provides command templates so users can copy commands and run them manually.
- Supports multiple device-state displays and modes: normal boot, Recovery, and adb sideload.

*Note: QtAdb does not currently support Windows versions earlier than Windows 10.*

## 🛠️ Functionality

### ℹ️ Device Info

- Get device model, screen resolution, screen density (DPI), Android ID, Android version, and processor info
- Change DPI, change screen resolution
- Live monitoring of CPU and memory usage

### ✔️ Activation

- Activation support for popular tool apps: [Brevent](https://brevent.jianyv.com/), [Icebox](https://iceboxdoc.catchingnow.com/), [StopApp](https://stopapp.https.gs/), [Shizuku](https://shizuku.rikka.app/zh-hans/), *Black Hole*, [Taichi](https://taichi.cool/), [Island](https://island.oasisfeng.com/), Scene, [FPS Monitor+](https://www.coolapk.com/apk/com.watchfps), [PermissionDog](https://www.coolapk.com/apk/com.web1n.permissiondog), [Hail](https://github.com/aistra0528/Hail), [APK Installer Lion](https://www.coolapk.com/apk/com.modosa.apkinstaller), [Dhizuku](https://github.com/iamr0s/Dhizuku)
- Grant apps the permissions they need: BatteryGuru (usage access, modify secure system settings, read DUMP)
- More apps are being added

### 🎮 Device Control

- Power control:
  - Shut down
  - Reboot to system
  - Reboot to Recovery
  - Reboot to Fastboot

- Key emulation:
  - System navigation: Back, Home, Menu, Recent Apps
  - Physical keys: Power, Volume +, Volume -, Mute, Camera shutter (while camera app is open), invoke assistant app
  - Media control: Play music, stop, previous track, resume, pause, next track
  - Other commands: Brightness -, Brightness +, sleep system, wake screen, hang up call
  - Launch system apps: Settings, Contacts, Dialer, Browser, Music, Calendar, Calculator

- Command line:
  - Run custom adb commands
  - Open a command-line window directly inside the adb environment

### 📦 Package Manager

  - Install apps
  - List known permissions
    - Can be opened in a separate, larger window
    - Output can be filtered by:
      - Grouped by permission group
      - Full details
      - Short summary
      - Dangerous permissions only
      - Permissions visible to the user only

  - List known permission groups
  - List packages
    - Uninstall, disable, enable, clear data
    - Get package name, installer, associated files, and other info
  - List all system features
  - List all libraries supported by the current device
  - Users
    - List all users on the current device
    - Delete a selected user

### 🔧 Recovery Functionality

- Sideload
  - While the device is in adb sideload mode, flash a zip package via sideload
  - **This is a dangerous feature — even used correctly, it can cause device malfunction. Only use it if you're confident you can troubleshoot problems.**
  - **Do not close the program while sideloading**

### 🔮 Other Features

- Accounts

  - View accounts logged in per-user on the device

- Remove the "!" warning icon

  - Change the verification server, with several presets (MIUI, EMUI, and other China-region verification servers)

- Change transition animations

  - Change animation duration
  - Change transition animation
  - Change window animation

- Status bar and navigation bar

  - Hide status bar icons: mute/vibrate, location, microphone, screen recording indicator, WiFi, hotspot, airplane mode, headset, alarm, Bluetooth, NFC
  - Reset status bar icons
  - Globally hide status bar / navigation bar
- Change system vibration intensity

### *🍘 Roadmap*

> Q: Why are there so few flashing-related commands? Why no features derived from modifying system files?
>
> A: They're higher risk, and this keeps beginners safer. That said, it's not off the table.

- Cross-platform support
- File management
- Integrate scrcpy
- Commands
  - Change screen margins
  - ~~Get Google Services Framework ID~~
- Console
  - Improve error handling

## 💕 Q&A

- **Q: There are other projects/apps also called QtAdb — how does this project relate to them?**

  A: I only found out there were already several projects named QtAdb while writing this doc (oops), but there's nothing to be done about it now, so I'm sticking with the name. Some of those earlier projects have richer feature sets, others are narrower but very solid, but all of them have been unmaintained for a long time. I may reference them in the future, but haven't so far (~~mostly because I can't fully understand them and don't have time~~).

- **Q: Isn't the environment already included? Why still won't it run?**

  A: You downloaded an archive — extract it fully before running. Also make sure USB debugging is enabled on your device and it's properly connected.

- **Q: I've extracted it and it still doesn't work**

  A: Some ADB tools (e.g. Autumn Box, Toolbox apps) don't kill the adb server they spawn when they exit; QtAdb may also fail to kill the adb process in time if it exits abnormally. Open Task Manager, end the "adb.exe" process, and try again. If it still doesn't work, try restarting your system.

- **Q: Why are there so many garbled-looking errors?**

  A: I've tried to minimize error noise as much as possible. If the "Unknown Error" dialog shows text that doesn't form a complete sentence, you can judge from context whether it's safe to ignore and check the other error message instead.

  > Tip: When Qt's process classes read adb's error output, they sometimes randomly split a single error message into multiple chunks, and each chunk gets reported as a separate error. So the keyword QtAdb needs to identify the error type may end up in only one chunk — or even get cut in half across two chunks. When that happens, QtAdb can't recognize the message and falls back to an "Unknown Error" dialog showing the raw text. There's no complete fix for this yet.

- **Q: An app won't install**

  A: Check whether you're trying a downgrade install, installing on an incompatible Android version, etc. Use the error message together with a search engine to diagnose.

- **Q: Sideload isn't responding**

  A: Sideload, like app installation, isn't fully implemented yet and is an unstable feature. If the sideload package is large, the main window may block for a long time — don't interact with it during that time; rely on the recovery output instead. **Please have some tolerance for rough edges before using this feature.**

- **Q: Key emulation doesn't do anything**

  A: This depends on the device — some ROMs don't support certain functions (e.g. play music, launch calculator). If you see an error, feel free to report it.

- **Q: Wireless debugging connection hangs**

  A: Depends on the situation: if a different phone can connect fine, the issue is likely on that phone's ROM — restart it and try again. If the device itself is fine, the router may be the problem — try a different WiFi network.

- **Q: Can't connect to WSA**

  A: Make sure **WSA is installed and running**. Installing it isn't enough — open the "Settings for Windows Subsystem for Android™" app from the Start menu, go to "Developer", and enable "Developer mode". After that, you may also need to go to "System" → "Files" to confirm WSA is actually running.

- **Q: The app crashes**

  A: Please file feedback describing what you were doing right before the crash. Thanks!

- **Q: Can I push for faster updates?**🥺

  A: ~~Can you buy me a coke instead?🥺~~ Sure, go ahead — it's still under active development, hasn't had a formal release yet, and needs a lot more testing.

## 🙋 Feedback

If you have suggestions for improving the code, or a new command usage you'd like added, please open an issue directly.

If there's an app you'd like activation support for, tell me the relevant command, ideally with a link to that app's docs/website — open an issue or contact me.

Thanks a lot for your input!

## 🧬 Resources

### Icons

- Primary: [RemixIcon](https://github.com/Remix-Design/RemixIcon)

- Supplementary: [IconPark](https://github.com/bytedance/IconPark)

### Fonts

- [lxgw/LxgwWenKai-Lite: The lite edition of LXGW WenKai. (github.com)](https://github.com/lxgw/LxgwWenKai-Lite)

## Build

- Qt 6.2.4 is recommended, with the MinGW kit.
- The working directory is changed to `./Resources/platform-tools` when the mainwindow class is constructed — make sure the `Resources` folder is in the right place for both debug and release builds.

## 🤙 Contact

- GitHub: @[LapplandSp](https://github.com/LapplandSP)

- Email: DXLin666@outlook.com

- Telegram: @[LapplandSP](https://t.me/LapplandSP)

- QQ Channel: [Click to join](https://pd.qq.com/s/k96ej1)

- QQ Group: 860105291
