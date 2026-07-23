import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

// Package Manager page (MIGRATION_ROADMAP.md Phase 3c). Loaded on demand by Main.qml.
// Same adb commands as sp_packages / sp_installer / tp_packageProfile.
Item {
    anchors.fill: parent

    FileDialog {
        id: apkDialog
        title: "Select APK"
        nameFilters: ["APK files (*.apk)"]
        onAccepted: bridge.installApk(selectedFile)
    }

    Dialog {
        id: packageDialog
        title: bridge.selectedPackageName
        modal: true
        anchors.centerIn: parent
        width: 420
        standardButtons: Dialog.Close

        ColumnLayout {
            width: parent.width
            spacing: 8

            Label { text: "Path:"; font.bold: true }
            Label { text: bridge.selectedPackagePath; wrapMode: Text.WrapAnywhere; Layout.fillWidth: true }
            Label { text: "Installer:"; font.bold: true }
            Label { text: bridge.selectedPackageInstaller; wrapMode: Text.WrapAnywhere; Layout.fillWidth: true }

            Label {
                id: tipLabel
                Layout.topMargin: 8
                color: "#b00020"
                visible: text.length > 0
            }

            RowLayout {
                Layout.topMargin: 8
                spacing: 8

                Button {
                    text: "Enable"
                    onClicked: { bridge.enableSelectedPackage(); tipLabel.text = "'Enable' command executed" }
                }
                Button {
                    text: "Disable"
                    onClicked: { bridge.disableSelectedPackage(); tipLabel.text = "'Disable' command executed" }
                }
                Button {
                    text: "Clear Data"
                    onClicked: { bridge.clearSelectedPackageData(); tipLabel.text = "'Clear Data' command executed" }
                }
                Button {
                    text: "Uninstall"
                    onClicked: {
                        bridge.uninstallSelectedPackage()
                        packageDialog.close()
                    }
                }
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        // APK install flow (same as sp_installer).
        ColumnLayout {
            spacing: 8

            Label { text: "Install APK"; font.bold: true; font.pixelSize: 16 }

            RowLayout {
                spacing: 8
                Button { text: "Select APK…"; onClicked: apkDialog.open() }
                BusyIndicator { running: bridge.installInProgress; visible: running; Layout.preferredWidth: 24; Layout.preferredHeight: 24 }
                Label { text: bridge.installStatus; Layout.fillWidth: true }
            }
        }

        // Package list with filters (same as sp_packages).
        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 8

            Label { text: "Packages"; font.bold: true; font.pixelSize: 16 }

            RowLayout {
                spacing: 12
                CheckBox { id: enabledCheck; text: "Enabled (-e)" }
                CheckBox { id: disabledCheck; text: "Disabled (-d)" }
                CheckBox { id: systemCheck; text: "System (-s)" }
                CheckBox { id: thirdPartyCheck; text: "Third-party (-3)" }
                Button {
                    text: "Refresh"
                    onClicked: bridge.refreshPackages(enabledCheck.checked, disabledCheck.checked, systemCheck.checked, thirdPartyCheck.checked)
                }
                BusyIndicator { running: bridge.packageListLoading; visible: running; Layout.preferredWidth: 24; Layout.preferredHeight: 24 }
            }

            ListView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                model: bridge.packageList
                delegate: ItemDelegate {
                    width: ListView.view.width
                    text: modelData
                    onClicked: { bridge.selectPackage(modelData); packageDialog.open() }
                }
            }
        }
    }

    Component.onCompleted: bridge.refreshPackages(false, false, false, false)
}
