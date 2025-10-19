#pragma once

#include <QObject>
#include <QTimer>
#include <QVector>
#include <QPointF>
#include <QJsonArray>

class CitySimulator : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int vehicleCount READ vehicleCount NOTIFY vehicleCountChanged)
    Q_PROPERTY(int tick READ tick NOTIFY tickChanged)
    Q_PROPERTY(double spawnProbability READ spawnProbability WRITE setSpawnProbability NOTIFY spawnProbabilityChanged)
    Q_PROPERTY(double speedFactor READ speedFactor WRITE setSpeedFactor NOTIFY speedFactorChanged)

public:
    explicit CitySimulator(QObject *parent = nullptr);

    int vehicleCount() const { return m_vehicles.size(); }
    int tick() const { return m_tick; }

    double spawnProbability() const { return m_spawnProbability; }
    void setSpawnProbability(double p);

    double speedFactor() const { return m_speedFactor; }
    void setSpeedFactor(double s);

    Q_INVOKABLE void saveScenario(const QString &filePath) const;
    Q_INVOKABLE bool loadScenario(const QString &filePath);
    Q_INVOKABLE bool exportHistoryCsv(const QString &filePath) const;

    Q_INVOKABLE QVariantList vehiclePositions() const; // for QML consumption
    Q_INVOKABLE QVariantList history() const;

public slots:
    void start();
    void stop();
    void reset();

signals:
    void vehicleCountChanged();
    void tickChanged();
    void spawnProbabilityChanged();
    void speedFactorChanged();

private slots:
    void onTick();

private:
    struct Vehicle { QPointF pos; QPointF vel; };

    QTimer m_timer;
    QVector<Vehicle> m_vehicles;
    int m_tick = 0;

    // params
    double m_spawnProbability = 0.3; // per tick
    double m_speedFactor = 1.0;

    // history buffer of vehicle counts
    QVector<int> m_history;
    int m_historyMax = 300; // keep last 300 ticks
};
