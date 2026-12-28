#include "nexuswidget.h"
#include <QPainter>
#include <QKeyEvent>
#include <QtMath>
#include <algorithm>

static QPointF normalized(QPointF v) {
    const qreal len = std::hypot(v.x(), v.y());
    return len > 0.001 ? v / len : QPointF(1, 0);
}
static qreal distance(QPointF a, QPointF b) {
    return std::hypot(a.x()-b.x(), a.y()-b.y());
}

NexusWidget::NexusWidget(QWidget *parent) : QWidget(parent) {
    setWindowTitle("NEXUS");
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint |
                   Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setAttribute(Qt::WA_NoSystemBackground, true);
    setAttribute(Qt::WA_TransparentForMouseEvents, true);
    setFocusPolicy(Qt::NoFocus);
    // Screen-sized transparent visual layer. Wayland may restrict this behavior.
    const QRect screen = QApplication::primaryScreen()->geometry();
    setGeometry(screen);
    setCursor(Qt::BlankCursor);
    crystals.resize(46);
}

void NexusWidget::initializeChain(const QPointF &at) {
    pointer = previousPointer = at;
    QPointF dir(-1, 0);
    for (int i = 0; i < crystals.size(); ++i) {
        auto &c = crystals[i];
        c.p = at - dir * (i * 3.5);
        c.v = QPointF(0, 0);
        c.size = i == 0 ? 7.0 : std::max(2.0, 5.5 - i * 0.075);
        c.angle = 0.0;
    }
    initialized = true;
}

void NexusWidget::step(const QPoint globalPointer) {
    QPointF local = mapFromGlobal(globalPointer);
    if (!initialized) initializeChain(local);
    pointer = local;
    QPointF delta = pointer - previousPointer;
    speed = std::hypot(delta.x(), delta.y());
    previousPointer = pointer;

    crystals[0].p = pointer;
    crystals[0].v = delta * 0.7;

    // Individual follower integration: each crystal follows its immediate
    // predecessor, rather than being placed as a rigid head/body/tail group.
    for (int i = 1; i < crystals.size(); ++i) {
        Crystal &c = crystals[i];
        const Crystal &lead = crystals[i - 1];
        QPointF toLead = lead.p - c.p;
        QPointF dir = normalized(toLead);
        qreal targetGap = 4.1 + std::min(speed * 0.025, 3.0) + i * 0.018;
        QPointF target = lead.p - dir * targetGap;
        QPointF force = (target - c.p) * 0.22;
        force += lead.v * 0.12;
        c.v += force;
        c.v *= 0.80;
        c.p += c.v;

        // Soft link-length correction keeps the chain connected while leaving
        // the crystals free to lag, bend, and flow individually.
        QPointF link = c.p - lead.p;
        qreal len = std::hypot(link.x(), link.y());
        if (len > targetGap * 1.55 && len > 0.001)
            c.p = lead.p + normalized(link) * targetGap * 1.35;
    }
}

void NexusWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setCompositionMode(QPainter::CompositionMode_SourceOver);

    // Subtle connecting filament gives the individual facets a continuous
    // organism silhouette without rendering them as a single rigid pack.
    QPainterPath spine;
    if (!crystals.isEmpty()) {
        spine.moveTo(crystals[0].p);
        for (int i = 1; i < crystals.size(); ++i)
            spine.lineTo(crystals[i].p);
        QPen glow(QColor(35, 190, 255, 34), 7.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        p.setPen(glow);
        p.drawPath(spine);
        p.setPen(QPen(QColor(65, 220, 255, 75), 1.2));
        p.drawPath(spine);
    }

    for (int i = crystals.size() - 1; i >= 0; --i) {
        const Crystal &c = crystals[i];
        QPointF forward;
        if (i == 0) forward = normalized(crystals[0].v);
        else forward = normalized(crystals[i - 1].p - c.p);
        if (std::hypot(forward.x(), forward.y()) < 0.01) forward = QPointF(1,0);
        QPointF side(-forward.y(), forward.x());
        qreal s = c.size;
        qreal taper = std::max(0.48, 1.0 - i * 0.009);
        s *= taper;

        QPolygonF facet;
        facet << c.p + forward * s * 1.65
              << c.p + side * s * 0.85
              << c.p - forward * s * 0.95
              << c.p - side * s * 0.72;

        QColor base;
        if (i < 10) base = QColor(35, 220, 255);
        else if (i < 25) base = QColor(40, 150, 255);
        else base = QColor(130, 95, 255);
        int alpha = std::max(85, 235 - i * 2);
        base.setAlpha(alpha);

        p.setPen(QPen(QColor(base.red(), base.green(), base.blue(), alpha / 2), 0.8));
        p.setBrush(base);
        p.drawPolygon(facet);

        // Highlight facet: small offset triangular face.
        QPolygonF highlight;
        highlight << c.p + forward * s * 1.35
                  << c.p + side * s * 0.15
                  << c.p - forward * s * 0.35;
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(210, 250, 255, std::max(25, alpha / 2)));
        p.drawPolygon(highlight);
    }
}

void NexusWidget::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) close();
    QWidget::keyPressEvent(event);
}
