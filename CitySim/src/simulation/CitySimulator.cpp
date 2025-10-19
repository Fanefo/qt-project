
#include "CitySimulator.h"
#include <QRandomGenerator>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>

CitySimulator::CitySimulator(QObject *parent)
    : QObject(parent)
{
    connect(&m_timer, &QTimer::timeout, this, &CitySimulator::onTick);
    m_timer.setInterval(200); // 200 ms per simulation tick (more responsive)
}

void CitySimulator::setSpawnProbability(double p)
{
    if (p < 0.0) p = 0.0;
    if (p > 1.0) p = 1.0;
    if (!qFuzzyCompare(p + 1.0, m_spawnProbability + 1.0)) {
        m_spawnProbability = p;
        emit spawnProbabilityChanged();
    }
}

void CitySimulator::setSpeedFactor(double s)
{
    if (s < 0.0) s = 0.0;
    if (!qFuzzyCompare(s + 1.0, m_speedFactor + 1.0)) {
        m_speedFactor = s;
        emit speedFactorChanged();
    }
}

QVariantList CitySimulator::vehiclePositions() const
{
    QVariantList list;
    for (const auto &v : m_vehicles) {
        QVariantMap m;
        m["x"] = v.pos.x();
        m["y"] = v.pos.y();
        list.append(m);
    }
    return list;
}

void CitySimulator::start()
{
    if (!m_timer.isActive())
        m_timer.start();
}

void CitySimulator::stop()
{
    if (m_timer.isActive())
        m_timer.stop();
}

void CitySimulator::reset()
{
    stop();
    m_tick = 0;
    m_vehicles.clear();
    m_history.clear();
    emit tickChanged();
    emit vehicleCountChanged();
}

void CitySimulator::onTick()
{
    // spawn new vehicles probabilistically
    double r = QRandomGenerator::global()->bounded(1.0);
    if (r < m_spawnProbability) {
        Vehicle v;
        // spawn at random edge with random velocity towards inside
        int edge = QRandomGenerator::global()->bounded(4);
        double x = 0.0, y = 0.0;
        QPointF vel;
        switch (edge) {
            case 0: x = 0.0; y = QRandomGenerator::global()->bounded(0.0, 1.0); vel = QPointF(0.02, 0.0); break; // left -> right
            case 1: x = 1.0; y = QRandomGenerator::global()->bounded(0.0, 1.0); vel = QPointF(-0.02, 0.0); break; // right -> left
            case 2: x = QRandomGenerator::global()->bounded(0.0, 1.0); y = 0.0; vel = QPointF(0.0, 0.02); break; // top -> down
            default: x = QRandomGenerator::global()->bounded(0.0, 1.0); y = 1.0; vel = QPointF(0.0, -0.02); break; // bottom -> up
        }
        v.pos = QPointF(x, y);
        v.vel = vel;
        m_vehicles.append(v);
    }

    // update positions and remove out-of-bounds
    for (int i = m_vehicles.size() - 1; i >= 0; --i) {
        Vehicle &v = m_vehicles[i];
        v.pos += v.vel * m_speedFactor;
        if (v.pos.x() < -0.1 || v.pos.x() > 1.1 || v.pos.y() < -0.1 || v.pos.y() > 1.1) {
            m_vehicles.remove(i);
        }
    }

    // update history
    m_history.append(m_vehicles.size());
    if (m_history.size() > m_historyMax) m_history.pop_front();

    ++m_tick;
    emit vehicleCountChanged();
    emit tickChanged();
}

void CitySimulator::saveScenario(const QString &filePath) const
{
    QJsonObject root;
    root["spawnProbability"] = m_spawnProbability;
    root["speedFactor"] = m_speedFactor;
    QJsonArray vehs;
    for (const auto &v : m_vehicles) {
        QJsonObject obj;
        obj["x"] = v.pos.x();
        obj["y"] = v.pos.y();
        obj["vx"] = v.vel.x();
        obj["vy"] = v.vel.y();
        vehs.append(obj);
    }
    root["vehicles"] = vehs;

    QJsonDocument doc(root);
    QFile f(filePath);
    if (f.open(QIODevice::WriteOnly)) {
        f.write(doc.toJson());
        f.close();
    }
}

bool CitySimulator::loadScenario(const QString &filePath)
{
    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly)) return false;
    QByteArray data = f.readAll();
    f.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return false;
    QJsonObject root = doc.object();
    if (root.contains("spawnProbability")) setSpawnProbability(root["spawnProbability"].toDouble());
    if (root.contains("speedFactor")) setSpeedFactor(root["speedFactor"].toDouble());

    m_vehicles.clear();
    if (root.contains("vehicles") && root["vehicles"].isArray()) {
        QJsonArray arr = root["vehicles"].toArray();
        for (const auto &el : arr) {
            if (!el.isObject()) continue;
            QJsonObject obj = el.toObject();
            Vehicle v;
            v.pos.setX(obj["x"].toDouble());
            v.pos.setY(obj["y"].toDouble());
            v.vel.setX(obj["vx"].toDouble());
            v.vel.setY(obj["vy"].toDouble());
            m_vehicles.append(v);
        }
    }

    emit vehicleCountChanged();
    return true;
}

bool CitySimulator::exportHistoryCsv(const QString &filePath) const
{
    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream out(&f);
    out << "tick,vehicles\n";
    int start = m_tick - m_history.size() + 1;
    for (int i = 0; i < m_history.size(); ++i) {
        out << (start + i) << "," << m_history[i] << "\n";
    }
    f.close();
    return true;
}

QVariantList CitySimulator::history() const
{
    QVariantList list;
    for (int v : m_history) list.append(v);
    return list;
}

