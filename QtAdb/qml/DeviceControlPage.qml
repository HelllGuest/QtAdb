import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Device Control page (MIGRATION_ROADMAP.md Phase 3b). Loaded on demand by Main.qml.
// Same adb commands as sp_devControl_power / btnEmulator.
ScrollView {
    anchors.fill: parent
    contentWidth: availableWidth

    readonly property var keyEvents: [
        { label: "Back", code: 4 },
        { label: "Home", code: 3 },
        { label: "Menu", code: 82 },
        { label: "Recent Apps", code: 187 },
        { label: "Power", code: 26 },
        { label: "Vol Up", code: 24 },
        { label: "Vol Down", code: 25 },
        { label: "Mute", code: 164 },
        { label: "Camera", code: 27 },
        { label: "Play/Pause", code: 85 },
        { label: "Stop", code: 86 },
        { label: "Previous", code: 88 },
        { label: "Play", code: 126 },
        { label: "Pause", code: 127 },
        { label: "Next", code: 87 },
        { label: "Brightness Down", code: 220 },
        { label: "Brightness Up", code: 221 },
        { label: "Sleep", code: 223 },
        { label: "Wake", code: 276 },
        { label: "Assistant", code: 231 },
        { label: "Hang Up", code: 6 },
        { label: "Settings", code: 176 },
        { label: "Contacts", code: 207 },
        { label: "Phone", code: 5 },
        { label: "Browser", code: 64 },
        { label: "Music", code: 209 },
        { label: "Calendar", code: 208 },
        { label: "Calculator", code: 210 },
    ]

    ColumnLayout {
        width: parent.width
        spacing: 20

        ColumnLayout {
            spacing: 8

            Label { text: "Power"; font.bold: true; font.pixelSize: 16 }

            RowLayout {
                spacing: 8

                Button { text: "Power Off"; onClicked: bridge.powerOff() }
                Button { text: "Reboot to System"; onClicked: bridge.rebootSystem() }
                Button { text: "Reboot to Recovery"; onClicked: bridge.rebootRecovery() }
                Button { text: "Reboot to Bootloader"; onClicked: bridge.rebootBootloader() }
            }
        }

        ColumnLayout {
            spacing: 8

            Label { text: "Key Emulation"; font.bold: true; font.pixelSize: 16 }

            GridLayout {
                columns: 6
                rowSpacing: 8
                columnSpacing: 8

                Repeater {
                    model: keyEvents
                    delegate: Button {
                        text: modelData.label
                        onClicked: bridge.sendKeyEvent(modelData.code)
                    }
                }
            }
        }
    }
}
