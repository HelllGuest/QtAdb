#include "sonpagemanager.h"

sonPageManager::sonPageManager()
{
    process = new adbProcess();
    explainer = new textExplainer();
}

sonPageManager::~sonPageManager()
{
    //delete process;
    //delete explainer;
}

animationWidget* sonPageManager::selector(QWidget *parent , QString parentName, int key, device dev)
{
    if(parentName == "devInfo")
    {
        //qDebug() << "dev.addr=" << dev.addr;
        return createSonPageFor_devInfo(parent, key , dev);
        //return createSonPageFor_activator(parent);
    }
    else if(parentName == "activator")
    {
        return createSonPageFor_activator(parent, key , dev);
    }
    else if(parentName == "apps")
    {
        return createSonPageFor_apps(parent, key , dev);
    }
    else if(parentName == "devControl")
    {
        return createSonPageFor_devControl(parent, key , dev);
    }
    else if(parentName == "recovery")
    {
        return createSonPageFor_recovery(parent, key , dev);
    }
    else if(parentName == "advanced")
    {
        return createSonPageFor_advanced(parent, key , dev);
    }

    throw "failed to create sonPage!";
    return NULL;
}

animationWidget* sonPageManager::createSonPageFor_devInfo(QWidget *parent, int key, device dev)
{
    switch(key +1)
    {
    case 2:
    {
        sp_wmsize *page = new sp_wmsize(parent);
        page->setDev(dev);
        return page;
    }

    case 3:
    {
        sp_dpiChanger *page = new sp_dpiChanger(parent);
        page->setDev(dev);
        return page;
    }
        break;
    }
    return NULL;
}

animationWidget* sonPageManager::createSonPageFor_activator(QWidget *parent, int key, device dev)
{
    //sp_activator *page = new sp_activator(parent);
    //return page;
    switch(key + 1)
    {
    case 1 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/brevent.png);",
                    "Activate Brevent",
                    "Brevent™ does not require root or unlocking bootloader. It can effectively prevent malicious apps from running in the background, making your phone smooth and battery-saving.\n"
                    "Brevent mainly uses the following methods to limit background apps:\n"
                    "1. Disabled state. When an app is in the disabled state, it will not receive broadcasts sent by the Android system and GMS, thereby avoiding 'passive running'.\n"
                    "2. Standby. After standby, the app cannot access the network, execute tasks, sync, etc. This reduces the passive running of the app by the Android system, and even if it runs, its network activity is reduced.\n",
                    "adb -d shell sh /data/data/me.piebridge.brevent/brevent.sh");
        return page;
        break;
    }
    case 2  :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/icebox.png);",
                    "Activate IceBox - Device Admin",
                    "Before activating IceBox using **Device Admin** mode, please follow these steps:\n"
                    "1. Ensure IceBox is installed on the phone, remove screen lock, remove SIM card for Sony phones, turn on 'USB Debugging (Security Settings)' and turn off 'MIUI Optimization' for MIUI.\n"
                    "2. **Please log out of all accounts**, such as Xiaomi account, Huawei account, Google account, etc. You can log in again after activation. You can go to QtAdb's [Others] -> [Accounts] to view and delete accounts.\n"
                    "3. **Please delete all users**, including Second Space, etc. You can go to QtAdb's [Package Manager] -> [Users] to view existing users.\n",
                    "adb shell dpm set-device-owner com.catchingnow.icebox/.receiver.DPMReceiver");
        return page;
        break;
    }
    case 3 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/icebox.png);",
                    "Activate IceBox - Normal Mode",
                    "If you failed to configure IceBox in Device Admin mode, you can consider using normal ADB mode.\n"
                    "- Pros: No need for complex steps like deleting accounts, direct use\n"
                    "- Cons: Must be reactivated after every phone reboot, otherwise apps cannot be frozen/unfrozen\n"
                    "- Keep USB debugging always on after activation, set USB connection to 'Charge Only' (MIUI needs to enable 'USB Debugging (Security Settings)')\n",
                    "adb shell sh /sdcard/Android/data/com.catchingnow.icebox/files/start.sh");
        return page;
        break;
    }
    case 4 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/blackroom.png);", "Activate StopApp - Device Admin",
                    "Before activating StopApp using **Device Admin** mode, please note the following:\n"
                    "1. Turn on Developer Options and USB Debugging on the phone, set USB connection to 'Charge Only' (Xiaomi phones need to enable 'USB Debugging (Security Settings)' in Developer Options).\n"
                    "2. **Please log out of all accounts**, such as Xiaomi account, Huawei account, Google account, etc. You can log in again after activation. You can go to QtAdb's [Others] -> [Accounts] to view and delete accounts.\n"
                    "3. **Please delete all users**, including Second Space, etc. You can go to QtAdb's [Package Manager] -> [Users] to view existing users.\n",
                    "adb shell dpm set-device-owner web1n.stopapp/.receiver.AdminReceiver");
        return page;
        break;
    }
    case 5 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/blackroom.png);",
                    "Activate StopApp - Maxwell Demon",
                    "Maxwell Demon is a freezing mode of StopApp. With it, StopApp can freeze applications without Root permission.  \n"
                    "The Maxwell Demon engine has good compatibility with ROMs and will not have compatibility issues between Device Admin mode and ROMs.  \n"
                    "**Maxwell Demon Pros**  \n"
                    "- No need to remove accounts and users, extremely high activation success rate.  \n"
                    "- Fast freezing speed, freeze upon click.  \n\n"
                    "**Maxwell Demon Cons**  \n"
                    "- Invalid after shutdown, so it needs to be reactivated every time you turn on the phone. If not reactivated, frozen apps cannot be opened.  \n",
                    "adb shell sh /storage/emulated/0/Android/data/web1n.stopapp/files/starter.sh");
        return page;
        break;
    }
    case 6 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/shizuku.png);", "Activate Shizuku",
                    "Android 11 and above support wireless debugging, you can start Shizuku directly on the device.  \n"
                    "For unrooted devices, you need to use adb to start it.  \n"
                    "**Please Note**  \n"
                    "- You need to connect to the computer again after the device restarts.  \n"
                    "Shizuku may stop randomly on some custom systems, in this case:  \n\n"
                    "- Do not turn off 'USB Debugging' and 'Developer Options'  \n"
                    "- Ensure that the USB usage mode does not change during connection to the computer. The usual practice is to change the USB usage mode to 'Charge Only' in 'Developer Options'  \n"
                    "- After connecting USB, if a dialog box like 'Allow access to files' pops up, please do not click it, because clicking it will change the USB usage mode.  \n"
                    "- Do not click the dialog box that pops up after connecting USB on Sony devices.  \n",
                    "adb shell sh /sdcard/Android/data/moe.shizuku.privileged.api/start.sh");
        return page;
        break;
    }
    case 7 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/blackhole.png);", "Activate BlackHole",
                    "**BlackHole** has been removed from major platforms and help documents cannot be found.  \n"
                    "But you can still activate its Device Admin mode through QtAdb.  \n"
                    "**Please log out of all accounts**, such as Xiaomi account, Huawei account, Google account, etc. You can log in again after activation. You can go to QtAdb's [Others] -> [Accounts] to view and delete accounts.  \n"
                    "**Please delete all users**, including Second Space, etc. You can go to QtAdb's [Package Manager] -> [Users] to view existing users.  \n",
                    "adb shell dpm set-device-owner com.hld.apurikakusu/.receiver.DPMReceiver");
        return page;
        break;
    }
    case 8 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/taichi.png);", "Activate TaiChi",
                    "**Purpose of Yin Yang Portal**  \n"
                    "1. Can greatly optimize the process of creating and upgrading apps in TaiChi; no manual confirmation is required, the whole process can be done in one go.  \n"
                    "2. Additionally provides freezing function similar to IceBox; can freeze and hide apps.  \n\n"
                    "**Notes**  \n"
                    "1. First ensure that you have installed TaiChi.  \n"
                    "2. **Please log out of all accounts**, such as Xiaomi account, Huawei account, Google account, etc. You can log in again after activation. You can go to QtAdb's [Others] -> [Accounts] to view and delete accounts.  \n"
                    "3. **Please delete all users**, including Second Space, etc. You can go to QtAdb's [Package Manager] -> [Users] to view existing users.  \n",
                    "adb shell dpm set-device-owner me.weishu.exp/.DeviceAdmin");
        return page;
        break;
    }
    case 9 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/island.png);", "Activate Island - God Mode",
                    "Activate Island 'God Mode': (Can freeze any app, not limited to apps within Island space)  \n"
                    "1. **Please log out of all accounts**, such as Xiaomi account, Huawei account, Google account, etc. You can log in again after activation. You can go to QtAdb's [Others] -> [Accounts] to view and delete accounts.  \n"
                    "2. **Please delete all users**, including Second Space, etc. You can go to QtAdb's [Package Manager] -> [Users] to view existing users.  \n"
                    "3. If you have already created Island space (Work profile), you must first remove it in Island - Settings - Setup. After activating 'God Mode', you can recreate Island space.  \n",
                    "adb -d shell dpm set-device-owner com.oasisfeng.island/.IslandDeviceAdminReceiver");
        return page;
        break;
    }
    case 10 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/scene5.png);", "Activate Scene5",
                    "Activate ADB mode for Scene5  \n"
                    "Can use most viewing functions and some modification functions  \n",
                    "adb shell sh /sdcard/Android/data/com.omarea.vtools/up.sh");
        return page;
        break;
    }

    case 11 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/watchfps.png);", "Activate WatchFPS",
                    "Activate ADB mode for WatchFPS  \n"
                    "Visually display the current frame rate on the screen.  \n"
                    "Convenient, simple, beautiful.  \n"
                    "No complex operations, no risks  \n",
                    "adb shell sh /sdcard/Download/watchfps/watchfps.sh");
        return page;
        break;
    }

    case 12 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/permissiondog.png);", "Activate PermissionDog",
                    "Activate ADB mode for PermissionDog  \n"
                    "**What is AppOps?**  \n"
                    "AppOps is a permission management function existing within the Android system. Unlike the well-known Runtime Permissions, it has not opened a management entry so far, so this function is little known.  \n"
                    "Precisely because people including many developers do not understand AppOps, apps usually do not detect AppOps settings, so we can use it to refuse permissions applied by apps without being discovered by apps. (For example, an app cannot be used without granting location permission, we can set the AppOps location permission of this app to ignore. In this way, we can use this app normally after refusing location permission.)  \n"
                    "**What is PermissionDog?**  \n"
                    "We know that Android has not yet opened the AppOps management function. PermissionDog is a third-party tool that can manage AppOps settings.  \n",
                    "adb shell sh /storage/emulated/0/Android/data/com.web1n.permissiondog/files/starter.sh");
        return page;
        break;
    }

    case 13 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/hail.png);", "Activate Hail",
                    "Activate 'Device Owner - Hide' mode for Hail  \n"
                    "This mode hides apps by setting Hail as Device Owner and calling ```DevicePolicyManager.setApplicationHidden``` method.  \n"
                    "**Please log out of all accounts**, such as Xiaomi account, Huawei account, Google account, etc. You can log in again after activation. You can go to QtAdb's [Others] -> [Accounts] to view and delete accounts.  \n"
                    "**Please delete all users**, including Second Space, etc. You can go to QtAdb's [Package Manager] -> [Users] to view existing users.  \n",
                    "adb shell dpm set-device-owner com.aistra.hail/.receiver.DeviceAdminReceiver");
        return page;
        break;
    }

    case 14 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/bg.png);", "Grant Usage Access to BatteryGuru",
                    "Grant Usage Access to BatteryGuru  \n"
                    "May not work on some custom ROMs  \n"
                    "Grant permission to the application, otherwise some functions of BatteryGuru will not work.  \n",
                    "adb shell pm grant com.paget96.batteryguru android.permission.PACKAGE_USAGE_STATS");
        return page;
        break;
    }

    case 15 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/bg.png);", "Grant Write Secure Settings to BatteryGuru",
                    "Grant Write Secure Settings permission to BatteryGuru  \n"
                    "May not work on some custom ROMs  \n"
                    "Used to change some system settings, such as Android Doze parameters or system power saving state  \n"
                    "Can also use Root  \n",
                    "adb shell pm grant com.paget96.batteryguru android.permission.WRITE_SECURE_SETTINGS");
        return page;
        break;
    }

    case 16 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/bg.png);", "Grant DUMP Permission to BatteryGuru",
                    "Grant Read DUMP permission to BatteryGuru  \n"
                    "May not work on some custom ROMs  \n"
                    "Permission to allow apps to check internal system state, used to detect setting status (e.g. Idle and Doze modes).  \n"
                    "Can also use Root  \n",
                    "adb shell pm grant com.paget96.batteryguru android.permission.DUMP");
        return page;
        break;
    }

    case 17 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/apkinstaller.png);", "Activate ApkInstaller",
                    "Activate ApkInstaller - DPM  \n"
                    "The main function of ApkInstaller is to install APKs and uninstall apps  \n"
                    "Most custom systems other than native Android cannot set this app as the default installation and uninstallation app due to system restrictions. Moreover, when installation is initiated, these systems will directly let the system default package installer handle it, and there is no good solution.  \n"
                    "In this case, it is recommended to use the 'Install Selected File' function within this app or use some file managers that support choosing the opening method to initiate installation.  \n"
                    "Please turn off Google Play's security scan before installation, please turn on USB installation in developer options, turn off monitoring ADB installation apps, etc. to prevent installation failure.  \n"
                    "**Please log out of all accounts**, such as Xiaomi account, Huawei account, Google account, etc. You can log in again after activation. You can go to QtAdb's [Others] -> [Accounts] to view and delete accounts.  \n"
                    "**Please delete all users**, including Second Space, etc. You can go to QtAdb's [Package Manager] -> [Users] to view existing users.  \n",
                    "adb shell dpm set-device-owner com.modosa.apkinstaller/.receiver.AdminReceiver");
        return page;
        break;
    }

    case 18 :
    {
        sp_activator *page = new sp_activator(parent);
        page->setDev(dev);
        page->setUp("border:0px;image:url(:/activatorApps/image/activatorApps/default.gif);", "Activate Dhizuku",
                    "Activate Dhizuku  \n"
                    "Dhizuku can be used to share Device Owner permission.  \n"
                    "Only one app can be set as Device Owner in the same system, and after granting, the app cannot be uninstalled.  \n"
                    "**Please log out of all accounts**, such as Xiaomi account, Huawei account, Google account, etc. You can log in again after activation. You can go to QtAdb's [Others] -> [Accounts] to view and delete accounts.  \n"
                    "**Please delete all users**, including Second Space, etc. You can go to QtAdb's [Package Manager] -> [Users] to view existing users.  \n",
                    "adb shell dpm set-device-owner com.rosan.dhizuku/.server.DhizukuDAReceiver");
        return page;
        break;
    }


    break;
    }

    return NULL;
}

animationWidget* sonPageManager::createSonPageFor_apps(QWidget *parent, int key, device dev)
{
    switch(key +1)
    {
    case 1:
    {
        sp_installer *page = new sp_installer(parent);
        page->setDev(dev);
        return page;
    }
    case 2:
    {
        sp_permissionGroups *page = new sp_permissionGroups(parent);
        page->setDev(dev);
        return page;
    }
    case 3:
    {
        sp_permissions *page = new sp_permissions(parent);
        page->setDev(dev);
        return page;
    }
    case 4:
    {
        sp_packages *page = new sp_packages(parent);
        page->setDev(dev);
        return page;
    }
    case 5:
    {
        //qDebug() << "SPM.DEV = " << dev.model;
        sp_features *page = new sp_features(parent);
        page->setDev(dev);
        return page;
    }
    case 6:
    {
        sp_libraries *page = new sp_libraries(parent);
        page->setDev(dev);
        return page;
    }
    case 7:
    {
        sp_users *page = new sp_users(parent);
        page->setDev(dev);
        return page;
    }
        break;
    }
    return NULL;
}

animationWidget* sonPageManager::createSonPageFor_devControl(QWidget *parent, int key, device dev)
{
    switch(key +1)
    {
    case 1:
    {
        sp_devControl_power *page = new sp_devControl_power(parent);
        page->setDev(dev);
        return page;
    }
    case 2:
    {
        btnEmulator *page = new btnEmulator(parent);
        page->setDev(dev);
        return page;
    }
        break;
    }
    return NULL;
}

animationWidget* sonPageManager::createSonPageFor_recovery(QWidget *parent, int key, device dev)
{
    switch(key +1)
    {
    case 1:
    {
        sp_recovery *page = new sp_recovery(parent);
        page->setDev(dev);
        return page;
    }
        break;
    }
    return NULL;
}

animationWidget* sonPageManager::createSonPageFor_advanced(QWidget *parent, int key, device dev)
{
    switch(key +1)
    {
    case 1:
    {
        sp_customize_cmd *page = new sp_customize_cmd(parent);
        //page->setDev(dev);
        return page;
    }
    case 2:
    {
        sp_accounts *page = new sp_accounts(parent);
        page->setDev(dev);
        return page;
    }
    case 3:
    {
        sp_captive_portal *page = new sp_captive_portal(parent);
        page->setDev(dev);
        return page;
    }
    case 4:
    {
        sp_scales *page = new sp_scales(parent);
        page->setDev(dev);
        return page;
    }
    case 5:
    {
        sp_status_bar *page = new sp_status_bar(parent);
        page->setDev(dev);
        return page;
    }

    case 6:
    {
        sp_vibrate *page = new sp_vibrate(parent);
        page->setDev(dev);
        return page;
    }

        break;
    }
    return NULL;
}
