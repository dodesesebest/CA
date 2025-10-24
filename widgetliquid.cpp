#include "widgetliquid.h"
#include "ui_widgetliquid.h"


WidgetLiquid::WidgetLiquid(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetLiquid)
{
    ui->setupUi(this);

    connect(ui->btnUpdate, &QPushButton::clicked,
            this, [=] (void) { emit updatedParameters(); });
    connect(ui->btnFreeAnchors, &QPushButton::clicked,
            this, [=] (void) { emit freeAnchors(); });
}

WidgetLiquid::~WidgetLiquid()
{
    delete ui;
}

double WidgetLiquid::getGravity() const {
    return ui->gravity->value();
}

double WidgetLiquid::getStiffness() const {
    return ui->springStiffness->value();
}

double WidgetLiquid::getDamping() const {
    return ui->springDamping->value();
}

Vec2 WidgetLiquid::getDimensions() const {
    return Vec2(ui->sizeX->value(),
                ui->sizeY->value());
}

Vec2i WidgetLiquid::getNumParticles() const {
    return Vec2i(ui->numParticlesX->value(),
                 ui->numParticlesY->value());
}

double WidgetLiquid::getParticleRadius() const {
    return ui->particleRad->value();
}

bool WidgetLiquid::showParticles() const {
    return ui->showParticles->isChecked();
}
