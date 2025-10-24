#ifndef WIDGETLiquid_H
#define WIDGETLiquid_H

#include <QWidget>
#include "defines.h"

namespace Ui {
class WidgetLiquid;
}

class WidgetLiquid : public QWidget
{
    Q_OBJECT

public:
    explicit WidgetLiquid(QWidget *parent = nullptr);
    ~WidgetLiquid();

    double getGravity()        const;
    double getStiffness()      const;
    double getDamping()        const;

    Vec2 getDimensions()       const;
    Vec2i getNumParticles()    const;
    double getParticleRadius() const;

    bool showParticles()       const;

signals:
    void updatedParameters();
    void freeAnchors();

private:
    Ui::WidgetLiquid *ui;
};

#endif // WIDGETLiquid_H
