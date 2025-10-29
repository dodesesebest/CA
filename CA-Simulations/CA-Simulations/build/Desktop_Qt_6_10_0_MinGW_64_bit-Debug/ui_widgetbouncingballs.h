/********************************************************************************
** Form generated from reading UI file 'widgetbouncingballs.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGETBOUNCINGBALLS_H
#define UI_WIDGETBOUNCINGBALLS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WidgetBouncingBalls
{
public:
    QFormLayout *formLayout;
    QLabel *label_2;
    QDoubleSpinBox *gravity;
    QLabel *label;
    QDoubleSpinBox *height;
    QLabel *label_4;
    QDoubleSpinBox *speed;
    QLabel *label_3;
    QDoubleSpinBox *angle;
    QLabel *label_5;
    QComboBox *solver1;
    QLabel *label_6;
    QComboBox *solver2;
    QCheckBox *sameZ;
    QCheckBox *trajectory;
    QLabel *label_7;
    QLabel *label_8;
    QDoubleSpinBox *k_elastic;
    QDoubleSpinBox *k_friction;

    void setupUi(QWidget *WidgetBouncingBalls)
    {
        if (WidgetBouncingBalls->objectName().isEmpty())
            WidgetBouncingBalls->setObjectName("WidgetBouncingBalls");
        WidgetBouncingBalls->resize(324, 453);
        formLayout = new QFormLayout(WidgetBouncingBalls);
        formLayout->setObjectName("formLayout");
        label_2 = new QLabel(WidgetBouncingBalls);
        label_2->setObjectName("label_2");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, label_2);

        gravity = new QDoubleSpinBox(WidgetBouncingBalls);
        gravity->setObjectName("gravity");
        gravity->setSingleStep(0.100000000000000);
        gravity->setValue(9.810000000000000);

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, gravity);

        label = new QLabel(WidgetBouncingBalls);
        label->setObjectName("label");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, label);

        height = new QDoubleSpinBox(WidgetBouncingBalls);
        height->setObjectName("height");
        height->setMaximum(100.000000000000000);
        height->setValue(30.000000000000000);

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, height);

        label_4 = new QLabel(WidgetBouncingBalls);
        label_4->setObjectName("label_4");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, label_4);

        speed = new QDoubleSpinBox(WidgetBouncingBalls);
        speed->setObjectName("speed");
        speed->setMaximum(50.000000000000000);
        speed->setValue(40.000000000000000);

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, speed);

        label_3 = new QLabel(WidgetBouncingBalls);
        label_3->setObjectName("label_3");

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, label_3);

        angle = new QDoubleSpinBox(WidgetBouncingBalls);
        angle->setObjectName("angle");
        angle->setMinimum(-90.000000000000000);
        angle->setMaximum(90.000000000000000);
        angle->setValue(45.000000000000000);

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, angle);

        label_5 = new QLabel(WidgetBouncingBalls);
        label_5->setObjectName("label_5");
        label_5->setStyleSheet(QString::fromUtf8("font-weight:bold;color:darkred"));

        formLayout->setWidget(4, QFormLayout::ItemRole::LabelRole, label_5);

        solver1 = new QComboBox(WidgetBouncingBalls);
        solver1->addItem(QString());
        solver1->addItem(QString());
        solver1->addItem(QString());
        solver1->addItem(QString());
        solver1->setObjectName("solver1");

        formLayout->setWidget(4, QFormLayout::ItemRole::FieldRole, solver1);

        label_6 = new QLabel(WidgetBouncingBalls);
        label_6->setObjectName("label_6");
        label_6->setStyleSheet(QString::fromUtf8("font-weight:bold;color:darkblue"));

        formLayout->setWidget(5, QFormLayout::ItemRole::LabelRole, label_6);

        solver2 = new QComboBox(WidgetBouncingBalls);
        solver2->setObjectName("solver2");

        formLayout->setWidget(5, QFormLayout::ItemRole::FieldRole, solver2);

        sameZ = new QCheckBox(WidgetBouncingBalls);
        sameZ->setObjectName("sameZ");

        formLayout->setWidget(7, QFormLayout::ItemRole::LabelRole, sameZ);

        trajectory = new QCheckBox(WidgetBouncingBalls);
        trajectory->setObjectName("trajectory");

        formLayout->setWidget(6, QFormLayout::ItemRole::LabelRole, trajectory);

        label_7 = new QLabel(WidgetBouncingBalls);
        label_7->setObjectName("label_7");

        formLayout->setWidget(8, QFormLayout::ItemRole::LabelRole, label_7);

        label_8 = new QLabel(WidgetBouncingBalls);
        label_8->setObjectName("label_8");
        label_8->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);

        formLayout->setWidget(9, QFormLayout::ItemRole::LabelRole, label_8);

        k_elastic = new QDoubleSpinBox(WidgetBouncingBalls);
        k_elastic->setObjectName("k_elastic");
        k_elastic->setDecimals(4);
        k_elastic->setMaximum(10.000000000000000);
        k_elastic->setSingleStep(0.010000000000000);

        formLayout->setWidget(8, QFormLayout::ItemRole::FieldRole, k_elastic);

        k_friction = new QDoubleSpinBox(WidgetBouncingBalls);
        k_friction->setObjectName("k_friction");
        k_friction->setDecimals(4);
        k_friction->setMaximum(10.000000000000000);
        k_friction->setSingleStep(0.001000000000000);

        formLayout->setWidget(9, QFormLayout::ItemRole::FieldRole, k_friction);


        retranslateUi(WidgetBouncingBalls);

        QMetaObject::connectSlotsByName(WidgetBouncingBalls);
    } // setupUi

    void retranslateUi(QWidget *WidgetBouncingBalls)
    {
        WidgetBouncingBalls->setWindowTitle(QCoreApplication::translate("WidgetBouncingBalls", "Form", nullptr));
        label_2->setText(QCoreApplication::translate("WidgetBouncingBalls", "Gravity accel", nullptr));
        label->setText(QCoreApplication::translate("WidgetBouncingBalls", "Initial height", nullptr));
        label_4->setText(QCoreApplication::translate("WidgetBouncingBalls", "Initial speed", nullptr));
        label_3->setText(QCoreApplication::translate("WidgetBouncingBalls", "Angle", nullptr));
        label_5->setText(QCoreApplication::translate("WidgetBouncingBalls", "Solver 1", nullptr));
        solver1->setItemText(0, QCoreApplication::translate("WidgetBouncingBalls", "Euler", nullptr));
        solver1->setItemText(1, QCoreApplication::translate("WidgetBouncingBalls", "Symplectic Euler", nullptr));
        solver1->setItemText(2, QCoreApplication::translate("WidgetBouncingBalls", "Midpoint", nullptr));
        solver1->setItemText(3, QCoreApplication::translate("WidgetBouncingBalls", "RK2", nullptr));

        label_6->setText(QCoreApplication::translate("WidgetBouncingBalls", "Solver 2", nullptr));
        sameZ->setText(QCoreApplication::translate("WidgetBouncingBalls", "Same Z coordinate", nullptr));
        trajectory->setText(QCoreApplication::translate("WidgetBouncingBalls", "Show trajectory", nullptr));
        label_7->setText(QCoreApplication::translate("WidgetBouncingBalls", "k_elastic", nullptr));
        label_8->setText(QCoreApplication::translate("WidgetBouncingBalls", "k_friction", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WidgetBouncingBalls: public Ui_WidgetBouncingBalls {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGETBOUNCINGBALLS_H
