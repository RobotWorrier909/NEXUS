#pragma once
#include <QWidget>
#include <QPointF>
#include <QVector>
#include <QElapsedTimer>

class NexusWidget final : public QWidget {
    Q_OBJECT
public:
    explicit NexusWidget(QWidget *parent = nullptr);
    void step(const QPoint globalPointer);
protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
private:
    struct Crystal {
        QPointF p;
        QPointF v;
        qreal angle = 0.0;
        qreal size = 5.0;
    };
    QVector<Crystal> crystals;
    QPointF pointer;
    QPointF previousPointer;
    qreal speed = 0.0;
    bool initialized = false;
    void initializeChain(const QPointF &at);
};
