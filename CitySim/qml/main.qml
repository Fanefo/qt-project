import QtQuick 2.15
import QtQuick.Controls 2.15
import CitySim 1.0

ApplicationWindow {
    id: root
    visible: true
    width: 900
    height: 700
    title: qsTr("CitySim - Smart City Simulator")

    CitySimulator { id: sim }

    Column {
        anchors.fill: parent
        spacing: 8
        padding: 12

        Row {
            spacing: 8
            Button { text: "Start"; onClicked: sim.start() }
            Button { text: "Stop"; onClicked: sim.stop() }
            Button { text: "Reset"; onClicked: sim.reset() }
            Button { text: "Save Scenario"; onClicked: sim.saveScenario("scenario.json") }
            Button { text: "Load Scenario"; onClicked: sim.loadScenario("scenario.json") }
            Button { text: "Export History CSV"; onClicked: sim.exportHistoryCsv("history.csv") }
            Text { text: "Tick: " + sim.tick }
            Text { text: "Vehicles: " + sim.vehicleCount }
        }

        Row {
            spacing: 12
            anchors.horizontalCenter: parent.horizontalCenter
            Rectangle {
                id: mapArea
                color: "#0f1720"
                width: parent.width * 0.7
                height: parent.height - 180
                radius: 6

                Canvas {
                    id: canvas
                    anchors.fill: parent
                    onPaint: {
                        var ctx = getContext("2d");
                        ctx.reset();
                        ctx.fillStyle = "#0f1720";
                        ctx.fillRect(0,0,width,height);

                        // draw grid
                        ctx.strokeStyle = "#1f2a33";
                        for (var i=0;i<10;++i) {
                            var x = i*(width/10);
                            ctx.beginPath(); ctx.moveTo(x,0); ctx.lineTo(x,height); ctx.stroke();
                            var y = i*(height/10);
                            ctx.beginPath(); ctx.moveTo(0,y); ctx.lineTo(width,y); ctx.stroke();
                        }

                        // draw vehicles
                        var vehicles = sim.vehiclePositions();
                        ctx.fillStyle = "#ffcc00";
                        for (var i=0;i<vehicles.length;++i) {
                            var v = vehicles[i];
                            var px = v.x * width;
                            var py = v.y * height;
                            ctx.beginPath(); ctx.arc(px,py,6,0,2*Math.PI); ctx.fill();
                        }
                    }
                    Component.onCompleted: canvas.requestPaint();
                    Connections {
                        target: sim
                        onVehicleCountChanged: canvas.requestPaint()
                        onTickChanged: canvas.requestPaint()
                    }
                }
            }

            Rectangle {
                id: sidePanel
                width: parent.width * 0.28
                height: parent.height - 180
                radius: 6
                color: "#0b1220"
                Column { anchors.fill: parent; anchors.margins: 10; spacing: 8
                    Text { text: "Parameters"; font.bold: true; color: "#ffffff" }
                    Row { spacing: 6; Text { text: "Spawn prob:"; color: "#ddd" } Slider { id: spawnSlider; from:0; to:1; stepSize:0.01; value: sim.spawnProbability; onValueChanged: sim.spawnProbability = value } Text { text: Math.round(spawnSlider.value*100)+"%"; color: "#ddd" } }
                    Row { spacing: 6; Text { text: "Speed factor:"; color: "#ddd" } Slider { id: speedSlider; from:0; to:3; stepSize:0.1; value: sim.speedFactor; onValueChanged: sim.speedFactor = value } Text { text: speedSlider.value.toFixed(1); color: "#ddd" } }

                    Text { text: "History (vehicles)"; font.bold:true; color:"#fff" }
                    Canvas { id: historyCanvas; height:150; anchors.left: parent.left; anchors.right: parent.right;
                        onPaint: {
                            var ctx = getContext("2d"); ctx.reset(); ctx.fillStyle="#071018"; ctx.fillRect(0,0,width,height);
                            var hist = sim.history();
                            if (hist.length === 0) return;
                            var maxv = 1;
                            for (var i=0;i<hist.length;++i) if (hist[i] > maxv) maxv = hist[i];
                            ctx.strokeStyle = "#2ecc71";
                            ctx.beginPath();
                            for (var i=0;i<hist.length;++i) {
                                var x = (i/(hist.length-1)) * width;
                                var y = height - (hist[i]/maxv) * height;
                                if (i===0) ctx.moveTo(x,y); else ctx.lineTo(x,y);
                            }
                            ctx.stroke();
                        }
                        Component.onCompleted: historyCanvas.requestPaint();
                        Connections { target: sim; onTickChanged: historyCanvas.requestPaint() }
                    }
                }
            }
        }
    }
}
