import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Device Info page (MIGRATION_ROADMAP.md Phase 3a). Loaded on demand by Main.qml.
ScrollView {
    anchors.fill: parent
    contentWidth: availableWidth

    ColumnLayout {
        width: parent.width
        spacing: 20

        ColumnLayout {
            spacing: 12

            Repeater {
                model: [
                    { label: "Device Model", value: bridge.infoModel },
                    { label: "Screen Resolution", value: bridge.infoResolution },
                    { label: "Density | DPI", value: bridge.infoDensity },
                    { label: "Android Id", value: bridge.infoAndroidId },
                    { label: "Android Version", value: bridge.infoAndroidVersion },
                    { label: "Processor | CPU", value: bridge.infoCpu },
                ]
                delegate: RowLayout {
                    Layout.fillWidth: true
                    spacing: 12
                    Label { text: modelData.label + ":"; font.bold: true; Layout.preferredWidth: 160 }
                    Label { text: modelData.value; wrapMode: Text.WordWrap; Layout.fillWidth: true }
                }
            }
        }

        // DPI change form (same commands as sp_dpiChanger).
        ColumnLayout {
            spacing: 8

            Label { text: "Change Density / DPI"; font.bold: true; font.pixelSize: 16 }
            Label { text: bridge.dpiManageInfo; wrapMode: Text.WordWrap }

            RowLayout {
                spacing: 8
                TextField {
                    id: dpiField
                    placeholderText: "e.g. 320"
                    validator: IntValidator { bottom: 1 }
                    Layout.preferredWidth: 120
                }
                Button {
                    text: "Set"
                    onClicked: { bridge.setDensity(dpiField.text); dpiField.clear() }
                }
                Button { text: "Refresh"; onClicked: bridge.refreshDpiManageInfo() }
            }
        }

        // Resolution change form (same commands as sp_wmsize).
        ColumnLayout {
            spacing: 8

            Label { text: "Change Resolution"; font.bold: true; font.pixelSize: 16 }
            Label { text: bridge.resolutionManageInfo; wrapMode: Text.WordWrap }

            RowLayout {
                spacing: 8
                TextField {
                    id: widthField
                    placeholderText: "width"
                    validator: IntValidator { bottom: 1 }
                    Layout.preferredWidth: 100
                }
                Label { text: "x" }
                TextField {
                    id: heightField
                    placeholderText: "height"
                    validator: IntValidator { bottom: 1 }
                    Layout.preferredWidth: 100
                }
                Button {
                    text: "Set"
                    onClicked: {
                        bridge.setResolution(widthField.text, heightField.text)
                        widthField.clear()
                        heightField.clear()
                    }
                }
                Button { text: "Refresh"; onClicked: bridge.refreshResolutionManageInfo() }
            }
        }
    }
}
