import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Device Info page (MIGRATION_ROADMAP.md Phase 3a). Loaded on demand by Main.qml.
Column {
    anchors.fill: parent
    anchors.margins: 16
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
            width: parent ? parent.width : 0
            spacing: 12
            Label { text: modelData.label + ":"; font.bold: true; Layout.preferredWidth: 160 }
            Label { text: modelData.value; wrapMode: Text.WordWrap; Layout.fillWidth: true }
        }
    }
}
