#include "widgetbouncingballs.h"
#include "ui_widgetbouncingballs.h"

WidgetBouncingBalls::WidgetBouncingBalls(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WidgetBouncingBalls)
{
    ui->setupUi(this);
}

WidgetBouncingBalls::~WidgetBouncingBalls()
{
    delete ui;
}

double WidgetBouncingBalls::getHeight() const {
    return ui->height->value();
}

double WidgetBouncingBalls::getK_Elastic() const {
    return ui->k_elastic->value();
}

double WidgetBouncingBalls::getK_Friction() const {
    return ui->k_friction->value();
}

double WidgetBouncingBalls::getGravity() const {
    return ui->gravity->value();
}

double WidgetBouncingBalls::getAngle() const {
    return ui->angle->value();
}

double WidgetBouncingBalls::getSpeed() const {
    return ui->speed->value();
}

int WidgetBouncingBalls::getSolver1() const {
    return ui->solver1->currentIndex();
}

int WidgetBouncingBalls::getSolver2() const {
    return ui->solver2->currentIndex();
}

bool WidgetBouncingBalls::renderSameZ() const {
    return ui->sameZ->isChecked();
}

bool WidgetBouncingBalls::renderTrajectory() const {
    return ui->trajectory->isChecked();
}

void WidgetBouncingBalls::setSolverTypes(const std::vector<std::string>& solvers) {
    ui->solver1->clear();
    ui->solver2->clear();
    for (const std::string& s : solvers) {
        ui->solver1->addItem(QString::fromStdString(s));
        ui->solver2->addItem(QString::fromStdString(s));
    }
}

void WidgetBouncingBalls::setSolver1(int idx) {
    ui->solver1->setCurrentIndex(idx);
}

void WidgetBouncingBalls::setSolver2(int idx) {
    ui->solver2->setCurrentIndex(idx);
}

