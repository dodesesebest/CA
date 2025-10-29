#ifndef WIDGETBOUNCINGBALLS_H
#define WIDGETBOUNCINGBALLS_H

#include <QWidget>

namespace Ui {
class WidgetBouncingBalls;
}

class WidgetBouncingBalls : public QWidget
{
    Q_OBJECT

public:
    explicit WidgetBouncingBalls(QWidget *parent = nullptr);
    ~WidgetBouncingBalls();

    double getGravity() const;
    double getHeight() const;
    double getAngle() const;
    double getSpeed() const;
    double getK_Elastic() const;
    double getK_Friction() const;
    int getSolver1() const;
    int getSolver2() const;
    bool renderSameZ() const;
    bool renderTrajectory() const;

    void setSolverTypes(const std::vector<std::string>& solvers);
    void setSolver1(int idx);
    void setSolver2(int idx);

private:
    Ui::WidgetBouncingBalls *ui;
};

#endif // WIDGETBOUNCINGBALLS_H
