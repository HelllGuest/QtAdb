import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Dev-only app shell for the Qt Quick migration (MIGRATION_ROADMAP.md Phase 2).
// Not wired into the shipping UI yet — launched only via QTADB_QML_PREVIEW=1.
ApplicationWindow {
    id: root
    width: 900
    height: 600
    visible: true
    title: "QtAdb QML Preview"

    header: ToolBar {
        RowLayout {
            anchors.fill: parent
            anchors.margins: 8
            spacing: 12

            Label {
                text: bridge.currentDeviceSummary
                font.bold: true
                Layout.fillWidth: true
            }

            ComboBox {
                id: deviceCombo
                model: bridge.deviceList
                textRole: "model"
                Layout.preferredWidth: 260
                currentIndex: bridge.currentDeviceIndex
                onActivated: bridge.currentDeviceIndex = currentIndex
            }

            ToolButton {
                text: "Refresh"
                onClicked: bridge.refreshDevices()
            }
        }
    }

    // Device Info (nav index 0) is loaded on demand: whenever it becomes the
    // active page for a connected device, or a different device is picked
    // while already on that page.
    function maybeLoadDeviceInfo() {
        if (bridge.currentPageIndex === 0 && bridge.deviceConnected)
            bridge.loadDeviceInfo()
    }

    Connections {
        target: bridge
        function onCurrentPageIndexChanged() { maybeLoadDeviceInfo() }
        function onCurrentDeviceIndexChanged() { maybeLoadDeviceInfo() }
    }

    Component.onCompleted: maybeLoadDeviceInfo()

    RowLayout {
        anchors.fill: parent
        spacing: 0

        ListView {
            id: navList
            Layout.preferredWidth: 200
            Layout.fillHeight: true
            model: bridge.navItems
            currentIndex: bridge.currentPageIndex

            delegate: ItemDelegate {
                width: navList.width
                text: modelData
                highlighted: index === bridge.currentPageIndex
                onClicked: bridge.currentPageIndex = index
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#f5f5f5"

            readonly property bool showDeviceInfo: bridge.currentPageIndex === 0 && bridge.deviceConnected

            Column {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 12
                visible: parent.showDeviceInfo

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

            Label {
                anchors.centerIn: parent
                visible: !parent.showDeviceInfo
                text: bridge.deviceConnected
                      ? bridge.navItems[bridge.currentPageIndex] + " page — not yet ported (see MIGRATION_ROADMAP.md Phase 3)"
                      : "Please select a device"
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                width: parent.width * 0.7
            }
        }
    }
}
