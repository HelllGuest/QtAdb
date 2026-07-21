import QtQuick
import QtQuick.Controls

// Dev-only scaffold window for the Qt Quick migration (MIGRATION_ROADMAP.md Phase 0).
// Not wired into the shipping UI yet — launched only via QTADB_QML_PREVIEW=1.
ApplicationWindow {
    id: root
    width: 480
    height: 320
    visible: true
    title: "QtAdb QML Preview"

    Column {
        anchors.centerIn: parent
        spacing: 12

        Label {
            text: "QtAdb Qt Quick scaffold"
            font.pixelSize: 20
        }

        Label {
            text: "App version: " + bridge.appVersion
        }
    }
}
