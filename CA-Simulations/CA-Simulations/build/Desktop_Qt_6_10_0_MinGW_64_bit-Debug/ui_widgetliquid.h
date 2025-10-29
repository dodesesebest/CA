/********************************************************************************
** Form generated from reading UI file 'widgetliquid.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGETLIQUID_H
#define UI_WIDGETLIQUID_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WidgetLiquid
{
public:
    QFormLayout *formLayout;
    QLabel *label;
    QDoubleSpinBox *gravity;
    QLabel *label_3;
    QDoubleSpinBox *springStiffness;
    QLabel *label_6;
    QDoubleSpinBox *springDamping;
    QCheckBox *showParticles;
    QPushButton *btnUpdate;
    QFrame *line;
    QLabel *label_2;
    QHBoxLayout *horizontalLayout;
    QDoubleSpinBox *sizeX;
    QDoubleSpinBox *sizeY;
    QLabel *label_4;
    QHBoxLayout *horizontalLayout_2;
    QSpinBox *numParticlesX;
    QSpinBox *numParticlesY;
    QLabel *label_8;
    QPushButton *btnFreeAnchors;
    QLabel *label_5;
    QDoubleSpinBox *particleRad;

    void setupUi(QWidget *WidgetLiquid)
    {
        if (WidgetLiquid->objectName().isEmpty())
            WidgetLiquid->setObjectName("WidgetLiquid");
        WidgetLiquid->resize(284, 457);
        formLayout = new QFormLayout(WidgetLiquid);
        formLayout->setObjectName("formLayout");
        label = new QLabel(WidgetLiquid);
        label->setObjectName("label");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, label);

        gravity = new QDoubleSpinBox(WidgetLiquid);
        gravity->setObjectName("gravity");
        gravity->setMaximum(100.000000000000000);
        gravity->setSingleStep(1.000000000000000);
        gravity->setValue(9.810000000000000);

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, gravity);

        label_3 = new QLabel(WidgetLiquid);
        label_3->setObjectName("label_3");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, label_3);

        springStiffness = new QDoubleSpinBox(WidgetLiquid);
        springStiffness->setObjectName("springStiffness");
        springStiffness->setMaximum(1000.000000000000000);
        springStiffness->setSingleStep(5.000000000000000);
        springStiffness->setValue(80.000000000000000);

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, springStiffness);

        label_6 = new QLabel(WidgetLiquid);
        label_6->setObjectName("label_6");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, label_6);

        springDamping = new QDoubleSpinBox(WidgetLiquid);
        springDamping->setObjectName("springDamping");
        springDamping->setMaximum(100.000000000000000);
        springDamping->setSingleStep(0.100000000000000);
        springDamping->setValue(0.500000000000000);

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, springDamping);

        showParticles = new QCheckBox(WidgetLiquid);
        showParticles->setObjectName("showParticles");
        showParticles->setChecked(false);

        formLayout->setWidget(3, QFormLayout::ItemRole::SpanningRole, showParticles);

        btnUpdate = new QPushButton(WidgetLiquid);
        btnUpdate->setObjectName("btnUpdate");

        formLayout->setWidget(4, QFormLayout::ItemRole::SpanningRole, btnUpdate);

        line = new QFrame(WidgetLiquid);
        line->setObjectName("line");
        line->setFrameShape(QFrame::Shape::HLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);

        formLayout->setWidget(5, QFormLayout::ItemRole::SpanningRole, line);

        label_2 = new QLabel(WidgetLiquid);
        label_2->setObjectName("label_2");

        formLayout->setWidget(6, QFormLayout::ItemRole::LabelRole, label_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        sizeX = new QDoubleSpinBox(WidgetLiquid);
        sizeX->setObjectName("sizeX");
        sizeX->setMaximum(200.000000000000000);
        sizeX->setSingleStep(10.000000000000000);
        sizeX->setValue(90.000000000000000);

        horizontalLayout->addWidget(sizeX);

        sizeY = new QDoubleSpinBox(WidgetLiquid);
        sizeY->setObjectName("sizeY");
        sizeY->setMaximum(200.000000000000000);
        sizeY->setSingleStep(10.000000000000000);
        sizeY->setValue(150.000000000000000);

        horizontalLayout->addWidget(sizeY);


        formLayout->setLayout(6, QFormLayout::ItemRole::FieldRole, horizontalLayout);

        label_4 = new QLabel(WidgetLiquid);
        label_4->setObjectName("label_4");

        formLayout->setWidget(7, QFormLayout::ItemRole::LabelRole, label_4);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        numParticlesX = new QSpinBox(WidgetLiquid);
        numParticlesX->setObjectName("numParticlesX");
        numParticlesX->setMinimum(2);
        numParticlesX->setMaximum(1000);
        numParticlesX->setSingleStep(5);
        numParticlesX->setValue(60);

        horizontalLayout_2->addWidget(numParticlesX);

        numParticlesY = new QSpinBox(WidgetLiquid);
        numParticlesY->setObjectName("numParticlesY");
        numParticlesY->setMinimum(2);
        numParticlesY->setMaximum(1000);
        numParticlesY->setSingleStep(5);
        numParticlesY->setValue(100);

        horizontalLayout_2->addWidget(numParticlesY);


        formLayout->setLayout(7, QFormLayout::ItemRole::FieldRole, horizontalLayout_2);

        label_8 = new QLabel(WidgetLiquid);
        label_8->setObjectName("label_8");

        formLayout->setWidget(9, QFormLayout::ItemRole::LabelRole, label_8);

        btnFreeAnchors = new QPushButton(WidgetLiquid);
        btnFreeAnchors->setObjectName("btnFreeAnchors");

        formLayout->setWidget(9, QFormLayout::ItemRole::FieldRole, btnFreeAnchors);

        label_5 = new QLabel(WidgetLiquid);
        label_5->setObjectName("label_5");

        formLayout->setWidget(8, QFormLayout::ItemRole::LabelRole, label_5);

        particleRad = new QDoubleSpinBox(WidgetLiquid);
        particleRad->setObjectName("particleRad");
        particleRad->setMinimum(0.010000000000000);
        particleRad->setMaximum(100.000000000000000);
        particleRad->setSingleStep(0.100000000000000);
        particleRad->setValue(0.500000000000000);

        formLayout->setWidget(8, QFormLayout::ItemRole::FieldRole, particleRad);


        retranslateUi(WidgetLiquid);

        QMetaObject::connectSlotsByName(WidgetLiquid);
    } // setupUi

    void retranslateUi(QWidget *WidgetLiquid)
    {
        WidgetLiquid->setWindowTitle(QCoreApplication::translate("WidgetLiquid", "Form", nullptr));
        label->setText(QCoreApplication::translate("WidgetLiquid", "Gravity", nullptr));
        label_3->setText(QCoreApplication::translate("WidgetLiquid", "Spring stiffness", nullptr));
        label_6->setText(QCoreApplication::translate("WidgetLiquid", "Spring damp", nullptr));
        showParticles->setText(QCoreApplication::translate("WidgetLiquid", "Show particles", nullptr));
        btnUpdate->setText(QCoreApplication::translate("WidgetLiquid", "Update", nullptr));
        label_2->setText(QCoreApplication::translate("WidgetLiquid", "Dimensions", nullptr));
        label_4->setText(QCoreApplication::translate("WidgetLiquid", "Num particles", nullptr));
        label_8->setText(QCoreApplication::translate("WidgetLiquid", "F: fix particle", nullptr));
        btnFreeAnchors->setText(QCoreApplication::translate("WidgetLiquid", "Free anchors", nullptr));
        label_5->setText(QCoreApplication::translate("WidgetLiquid", "Particle radius", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WidgetLiquid: public Ui_WidgetLiquid {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGETLIQUID_H
