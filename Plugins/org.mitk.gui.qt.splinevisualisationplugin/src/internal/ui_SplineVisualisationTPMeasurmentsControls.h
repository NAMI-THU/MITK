/********************************************************************************
** Form generated from reading UI file 'SplineVisualisationTPMeasurmentsControls.ui'
**
** Created by: Qt User Interface Compiler version 5.12.11
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SPLINEVISUALISATIONTPMEASURMENTSCONTROLS_H
#define UI_SPLINEVISUALISATIONTPMEASURMENTSCONTROLS_H

#include <QmitkToolTrackingStatusWidget.h>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "QmitkNavigationToolCreationWidget.h"
#include "QmitkTrackingDeviceConfigurationWidget.h"

QT_BEGIN_NAMESPACE

class Ui_SplineVisualisationTPMeasurmentsControls
{
public:
    QVBoxLayout *verticalLayout;
    QVBoxLayout *subcategories;
    QTabWidget *AllQTabsWidget;
    QWidget *threeDsplineInstrumentTracking;
    QTextEdit *textEdit;
    QPushButton *Show_point_Set;
    QLabel *labelWarning;
    QPushButton *Stop_point_Set;
    QLabel *pointset_reader_label;
    QPushButton *show_splines;
    QWidget *twoDGeneration;
    QWidget *twoDIGTMeasurement;
    QFrame *line;
    QLabel *ChooseTrackingPointer;
    QGroupBox *Configuration;
    QComboBox *m_TrackingPointerSelectionBox;
    QGroupBox *TrackingTools;
    QFrame *m_ConfigurationWidgetFrame;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_4;
    QLabel *m_ToolLabel;
    QSpacerItem *horizontalSpacer;
    QmitkTrackingDeviceConfigurationWidget *m_ConfigurationWidget;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout_9;
    QSpacerItem *horizontalSpacer_7;
    QVBoxLayout *verticalLayout_2;
    QPushButton *m_AutoDetectTools;
    QPushButton *m_AddSingleTool;
    QPushButton *m_LoadTools;
    QPushButton *m_ResetTools;
    QStackedWidget *m_TrackingToolsWidget;
    QWidget *page;
    QVBoxLayout *verticalLayout_11;
    QmitkToolTrackingStatusWidget *m_TrackingToolsStatusWidget;
    QFrame *m_TrackingControlsFrame;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_3;
    QLabel *m_TrackingControlLabel;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_11;
    QPushButton *m_ConnectDisconnectButton;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *m_StartStopTrackingButton;
    QHBoxLayout *horizontalLayout_11;
    QSpacerItem *horizontalSpacer_9;
    QLabel *m_TrackingFrozenLabel;
    QPushButton *m_FreezeUnfreezeTrackingButton;
    QWidget *page_2;
    QVBoxLayout *verticalLayout_10;
    QmitkNavigationToolCreationWidget *m_NavigationToolCreationWidget;
    QWidget *Logging;
    QGraphicsView *Logs;
    QRadioButton *m_CsvFormat;
    QCheckBox *m_SkipInvalidData;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout_4;
    QRadioButton *m_XmlFormat;
    QGroupBox *groupBox_4;
    QVBoxLayout *verticalLayout_6;
    QLabel *m_LoggingLabel;
    QLabel *m_LoggedFramesLabel;
    QWidget *layoutWidget_2;
    QHBoxLayout *horizontalLayout_5;
    QWidget *m_simpleWidget;
    QGridLayout *gridLayout_4;
    QHBoxLayout *horizontalLayout_25;
    QPushButton *m_ConnectSimpleMode;
    QPushButton *m_StartTrackingSimpleMode;
    QSpacerItem *horizontalSpacer_21;
    QPushButton *m_advancedUI;
    QWidget *layoutWidget_3;
    QHBoxLayout *horizontalLayout_7;
    QSpinBox *m_LoggedFramesLimit;
    QCheckBox *m_LoggingLimit;
    QPushButton *m_StopLogging;
    QPushButton *m_StartLogging;
    QPushButton *m_ChooseFile;
    QLabel *label;
    QLineEdit *m_LoggingFileName;
    QLabel *label_2;
    QWidget *Options;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout_15;
    QCheckBox *m_EnableOpenIGTLinkMicroService;
    QLabel *label_7;
    QComboBox *m_OpenIGTLinkDataFormat;
    QGroupBox *groupBox_5;
    QGridLayout *gridLayout_5;
    QCheckBox *showHideToolProjectionCheckBox;
    QComboBox *m_toolselector;
    QCheckBox *showHideToolAxisCheckBox;
    QGroupBox *m_UpdateRateOptionsGroupBox;
    QVBoxLayout *verticalLayout_14;
    QHBoxLayout *horizontalLayout_6;
    QLabel *m_OptionsUpdateRateLabel;
    QSpacerItem *horizontalSpacer_5;
    QSpinBox *m_UpdateRate;
    QCheckBox *m_UseDifferentUpdateRates;
    QHBoxLayout *horizontalLayout_8;
    QLabel *m_OptionsRenderUpdateRateLabel;
    QSpacerItem *horizontalSpacer_3;
    QSpinBox *m_RenderUpdateRate;
    QHBoxLayout *horizontalLayout_10;
    QLabel *m_OptionsLogUpdateRateLabel;
    QSpacerItem *horizontalSpacer_8;
    QSpinBox *m_LogUpdateRate;
    QCheckBox *m_DisableAllTimers;
    QGroupBox *m_OtherOptionsGroupBox;
    QVBoxLayout *verticalLayout_12;
    QCheckBox *m_ShowToolQuaternions;
    QCheckBox *m_SimpleUI;
    QLabel *label_6;
    QCheckBox *m_InverseMode;
    QLabel *m_RenderWarningLabel;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_7;
    QCheckBox *m_ShowTrackingVolume;
    QLabel *label_5;
    QComboBox *m_VolumeSelectionBox;

    void setupUi(QWidget *SplineVisualisationTPMeasurmentsControls)
    {
        if (SplineVisualisationTPMeasurmentsControls->objectName().isEmpty())
            SplineVisualisationTPMeasurmentsControls->setObjectName(QString::fromUtf8("SplineVisualisationTPMeasurmentsControls"));
        SplineVisualisationTPMeasurmentsControls->resize(739, 695);
        SplineVisualisationTPMeasurmentsControls->setMinimumSize(QSize(0, 0));
        verticalLayout = new QVBoxLayout(SplineVisualisationTPMeasurmentsControls);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        subcategories = new QVBoxLayout();
        subcategories->setSpacing(6);
        subcategories->setObjectName(QString::fromUtf8("subcategories"));
        AllQTabsWidget = new QTabWidget(SplineVisualisationTPMeasurmentsControls);
        AllQTabsWidget->setObjectName(QString::fromUtf8("AllQTabsWidget"));
        threeDsplineInstrumentTracking = new QWidget();
        threeDsplineInstrumentTracking->setObjectName(QString::fromUtf8("threeDsplineInstrumentTracking"));
        threeDsplineInstrumentTracking->setEnabled(true);
        textEdit = new QTextEdit(threeDsplineInstrumentTracking);
        textEdit->setObjectName(QString::fromUtf8("textEdit"));
        textEdit->setEnabled(true);
        textEdit->setGeometry(QRect(0, 30, 691, 331));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(textEdit->sizePolicy().hasHeightForWidth());
        textEdit->setSizePolicy(sizePolicy);
        Show_point_Set = new QPushButton(threeDsplineInstrumentTracking);
        Show_point_Set->setObjectName(QString::fromUtf8("Show_point_Set"));
        Show_point_Set->setGeometry(QRect(20, 420, 141, 41));
        labelWarning = new QLabel(threeDsplineInstrumentTracking);
        labelWarning->setObjectName(QString::fromUtf8("labelWarning"));
        labelWarning->setGeometry(QRect(0, 10, 171, 16));
        QFont font;
        font.setBold(true);
        font.setWeight(75);
        labelWarning->setFont(font);
        labelWarning->setFrameShape(QFrame::Box);
        labelWarning->setFrameShadow(QFrame::Raised);
        Stop_point_Set = new QPushButton(threeDsplineInstrumentTracking);
        Stop_point_Set->setObjectName(QString::fromUtf8("Stop_point_Set"));
        Stop_point_Set->setGeometry(QRect(270, 420, 141, 41));
        pointset_reader_label = new QLabel(threeDsplineInstrumentTracking);
        pointset_reader_label->setObjectName(QString::fromUtf8("pointset_reader_label"));
        pointset_reader_label->setGeometry(QRect(180, 370, 351, 41));
        QFont font1;
        font1.setPointSize(11);
        pointset_reader_label->setFont(font1);
        show_splines = new QPushButton(threeDsplineInstrumentTracking);
        show_splines->setObjectName(QString::fromUtf8("show_splines"));
        show_splines->setGeometry(QRect(540, 420, 141, 41));
        AllQTabsWidget->addTab(threeDsplineInstrumentTracking, QString());
        twoDGeneration = new QWidget();
        twoDGeneration->setObjectName(QString::fromUtf8("twoDGeneration"));
        AllQTabsWidget->addTab(twoDGeneration, QString());
        twoDIGTMeasurement = new QWidget();
        twoDIGTMeasurement->setObjectName(QString::fromUtf8("twoDIGTMeasurement"));
        line = new QFrame(twoDIGTMeasurement);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(0, 0, 591, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        ChooseTrackingPointer = new QLabel(twoDIGTMeasurement);
        ChooseTrackingPointer->setObjectName(QString::fromUtf8("ChooseTrackingPointer"));
        ChooseTrackingPointer->setGeometry(QRect(10, 40, 281, 21));
        ChooseTrackingPointer->setFont(font);
        Configuration = new QGroupBox(twoDIGTMeasurement);
        Configuration->setObjectName(QString::fromUtf8("Configuration"));
        Configuration->setGeometry(QRect(0, 20, 701, 101));
        m_TrackingPointerSelectionBox = new QComboBox(Configuration);
        m_TrackingPointerSelectionBox->setObjectName(QString::fromUtf8("m_TrackingPointerSelectionBox"));
        m_TrackingPointerSelectionBox->setGeometry(QRect(340, 50, 308, 20));
        TrackingTools = new QGroupBox(twoDIGTMeasurement);
        TrackingTools->setObjectName(QString::fromUtf8("TrackingTools"));
        TrackingTools->setGeometry(QRect(0, 140, 711, 501));
        QFont font2;
        font2.setPointSize(14);
        font2.setBold(true);
        font2.setWeight(75);
        TrackingTools->setFont(font2);
        m_ConfigurationWidgetFrame = new QFrame(TrackingTools);
        m_ConfigurationWidgetFrame->setObjectName(QString::fromUtf8("m_ConfigurationWidgetFrame"));
        m_ConfigurationWidgetFrame->setGeometry(QRect(0, 40, 691, 41));
        m_ConfigurationWidgetFrame->setFrameShape(QFrame::NoFrame);
        m_ConfigurationWidgetFrame->setFrameShadow(QFrame::Raised);
        gridLayout = new QGridLayout(m_ConfigurationWidgetFrame);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_4 = new QLabel(m_ConfigurationWidgetFrame);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_3->addWidget(label_4);

        m_ToolLabel = new QLabel(m_ConfigurationWidgetFrame);
        m_ToolLabel->setObjectName(QString::fromUtf8("m_ToolLabel"));

        horizontalLayout_3->addWidget(m_ToolLabel);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer);


        gridLayout->addLayout(horizontalLayout_3, 0, 0, 1, 1);

        m_ConfigurationWidget = new QmitkTrackingDeviceConfigurationWidget(TrackingTools);
        m_ConfigurationWidget->setObjectName(QString::fromUtf8("m_ConfigurationWidget"));
        m_ConfigurationWidget->setGeometry(QRect(0, 130, 701, 181));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::MinimumExpanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(m_ConfigurationWidget->sizePolicy().hasHeightForWidth());
        m_ConfigurationWidget->setSizePolicy(sizePolicy1);
        layoutWidget = new QWidget(TrackingTools);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(0, 80, 683, 146));
        horizontalLayout_9 = new QHBoxLayout(layoutWidget);
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        horizontalLayout_9->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer_7 = new QSpacerItem(13, 49, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_9->addItem(horizontalSpacer_7);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        m_AutoDetectTools = new QPushButton(layoutWidget);
        m_AutoDetectTools->setObjectName(QString::fromUtf8("m_AutoDetectTools"));
        m_AutoDetectTools->setMinimumSize(QSize(120, 0));

        verticalLayout_2->addWidget(m_AutoDetectTools);

        m_AddSingleTool = new QPushButton(layoutWidget);
        m_AddSingleTool->setObjectName(QString::fromUtf8("m_AddSingleTool"));
        m_AddSingleTool->setMinimumSize(QSize(120, 0));

        verticalLayout_2->addWidget(m_AddSingleTool);

        m_LoadTools = new QPushButton(layoutWidget);
        m_LoadTools->setObjectName(QString::fromUtf8("m_LoadTools"));
        m_LoadTools->setMinimumSize(QSize(120, 0));

        verticalLayout_2->addWidget(m_LoadTools);

        m_ResetTools = new QPushButton(layoutWidget);
        m_ResetTools->setObjectName(QString::fromUtf8("m_ResetTools"));
        m_ResetTools->setMinimumSize(QSize(120, 0));

        verticalLayout_2->addWidget(m_ResetTools);


        horizontalLayout_9->addLayout(verticalLayout_2);

        m_TrackingToolsWidget = new QStackedWidget(TrackingTools);
        m_TrackingToolsWidget->setObjectName(QString::fromUtf8("m_TrackingToolsWidget"));
        m_TrackingToolsWidget->setGeometry(QRect(0, 230, 701, 281));
        m_TrackingToolsWidget->setLineWidth(0);
        page = new QWidget();
        page->setObjectName(QString::fromUtf8("page"));
        verticalLayout_11 = new QVBoxLayout(page);
        verticalLayout_11->setSpacing(6);
        verticalLayout_11->setContentsMargins(11, 11, 11, 11);
        verticalLayout_11->setObjectName(QString::fromUtf8("verticalLayout_11"));
        m_TrackingToolsStatusWidget = new QmitkToolTrackingStatusWidget(page);
        m_TrackingToolsStatusWidget->setObjectName(QString::fromUtf8("m_TrackingToolsStatusWidget"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Minimum);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(m_TrackingToolsStatusWidget->sizePolicy().hasHeightForWidth());
        m_TrackingToolsStatusWidget->setSizePolicy(sizePolicy2);
        m_TrackingControlsFrame = new QFrame(m_TrackingToolsStatusWidget);
        m_TrackingControlsFrame->setObjectName(QString::fromUtf8("m_TrackingControlsFrame"));
        m_TrackingControlsFrame->setGeometry(QRect(-10, 80, 701, 181));
        m_TrackingControlsFrame->setFrameShape(QFrame::NoFrame);
        m_TrackingControlsFrame->setFrameShadow(QFrame::Raised);
        verticalLayout_3 = new QVBoxLayout(m_TrackingControlsFrame);
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setContentsMargins(11, 11, 11, 11);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        label_3 = new QLabel(m_TrackingControlsFrame);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        QFont font3;
        font3.setPointSize(10);
        font3.setBold(true);
        font3.setWeight(75);
        label_3->setFont(font3);
        label_3->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);

        verticalLayout_3->addWidget(label_3);

        m_TrackingControlLabel = new QLabel(m_TrackingControlsFrame);
        m_TrackingControlLabel->setObjectName(QString::fromUtf8("m_TrackingControlLabel"));

        verticalLayout_3->addWidget(m_TrackingControlLabel);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer_11 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_11);

        m_ConnectDisconnectButton = new QPushButton(m_TrackingControlsFrame);
        m_ConnectDisconnectButton->setObjectName(QString::fromUtf8("m_ConnectDisconnectButton"));
        m_ConnectDisconnectButton->setMinimumSize(QSize(142, 0));

        horizontalLayout->addWidget(m_ConnectDisconnectButton);


        verticalLayout_3->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        m_StartStopTrackingButton = new QPushButton(m_TrackingControlsFrame);
        m_StartStopTrackingButton->setObjectName(QString::fromUtf8("m_StartStopTrackingButton"));
        m_StartStopTrackingButton->setMinimumSize(QSize(142, 0));

        horizontalLayout_2->addWidget(m_StartStopTrackingButton);


        verticalLayout_3->addLayout(horizontalLayout_2);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setSpacing(6);
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        horizontalSpacer_9 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_11->addItem(horizontalSpacer_9);

        m_TrackingFrozenLabel = new QLabel(m_TrackingControlsFrame);
        m_TrackingFrozenLabel->setObjectName(QString::fromUtf8("m_TrackingFrozenLabel"));

        horizontalLayout_11->addWidget(m_TrackingFrozenLabel);

        m_FreezeUnfreezeTrackingButton = new QPushButton(m_TrackingControlsFrame);
        m_FreezeUnfreezeTrackingButton->setObjectName(QString::fromUtf8("m_FreezeUnfreezeTrackingButton"));
        m_FreezeUnfreezeTrackingButton->setEnabled(true);
        m_FreezeUnfreezeTrackingButton->setMinimumSize(QSize(142, 0));

        horizontalLayout_11->addWidget(m_FreezeUnfreezeTrackingButton);


        verticalLayout_3->addLayout(horizontalLayout_11);


        verticalLayout_11->addWidget(m_TrackingToolsStatusWidget);

        m_TrackingToolsWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName(QString::fromUtf8("page_2"));
        verticalLayout_10 = new QVBoxLayout(page_2);
        verticalLayout_10->setSpacing(6);
        verticalLayout_10->setContentsMargins(11, 11, 11, 11);
        verticalLayout_10->setObjectName(QString::fromUtf8("verticalLayout_10"));
        m_NavigationToolCreationWidget = new QmitkNavigationToolCreationWidget(page_2);
        m_NavigationToolCreationWidget->setObjectName(QString::fromUtf8("m_NavigationToolCreationWidget"));

        verticalLayout_10->addWidget(m_NavigationToolCreationWidget);

        m_TrackingToolsWidget->addWidget(page_2);
        AllQTabsWidget->addTab(twoDIGTMeasurement, QString());
        Logging = new QWidget();
        Logging->setObjectName(QString::fromUtf8("Logging"));
        Logs = new QGraphicsView(Logging);
        Logs->setObjectName(QString::fromUtf8("Logs"));
        Logs->setGeometry(QRect(10, 500, 681, 151));
        m_CsvFormat = new QRadioButton(Logging);
        m_CsvFormat->setObjectName(QString::fromUtf8("m_CsvFormat"));
        m_CsvFormat->setGeometry(QRect(350, 200, 328, 17));
        m_CsvFormat->setChecked(true);
        m_SkipInvalidData = new QCheckBox(Logging);
        m_SkipInvalidData->setObjectName(QString::fromUtf8("m_SkipInvalidData"));
        m_SkipInvalidData->setGeometry(QRect(350, 230, 328, 17));
        layoutWidget1 = new QWidget(Logging);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(40, 34, 281, 31));
        horizontalLayout_4 = new QHBoxLayout(layoutWidget1);
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        m_XmlFormat = new QRadioButton(Logging);
        m_XmlFormat->setObjectName(QString::fromUtf8("m_XmlFormat"));
        m_XmlFormat->setGeometry(QRect(350, 170, 328, 17));
        groupBox_4 = new QGroupBox(Logging);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        groupBox_4->setGeometry(QRect(350, 330, 328, 65));
        verticalLayout_6 = new QVBoxLayout(groupBox_4);
        verticalLayout_6->setSpacing(6);
        verticalLayout_6->setContentsMargins(11, 11, 11, 11);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        m_LoggingLabel = new QLabel(groupBox_4);
        m_LoggingLabel->setObjectName(QString::fromUtf8("m_LoggingLabel"));

        verticalLayout_6->addWidget(m_LoggingLabel);

        m_LoggedFramesLabel = new QLabel(groupBox_4);
        m_LoggedFramesLabel->setObjectName(QString::fromUtf8("m_LoggedFramesLabel"));

        verticalLayout_6->addWidget(m_LoggedFramesLabel);

        layoutWidget_2 = new QWidget(Logging);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(90, 190, 204, 25));
        horizontalLayout_5 = new QHBoxLayout(layoutWidget_2);
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        m_simpleWidget = new QWidget(Logging);
        m_simpleWidget->setObjectName(QString::fromUtf8("m_simpleWidget"));
        m_simpleWidget->setGeometry(QRect(249, 892, 303, 70));
        gridLayout_4 = new QGridLayout(m_simpleWidget);
        gridLayout_4->setSpacing(6);
        gridLayout_4->setContentsMargins(11, 11, 11, 11);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        horizontalLayout_25 = new QHBoxLayout();
        horizontalLayout_25->setSpacing(6);
        horizontalLayout_25->setObjectName(QString::fromUtf8("horizontalLayout_25"));
        m_ConnectSimpleMode = new QPushButton(m_simpleWidget);
        m_ConnectSimpleMode->setObjectName(QString::fromUtf8("m_ConnectSimpleMode"));
        m_ConnectSimpleMode->setMinimumSize(QSize(70, 50));

        horizontalLayout_25->addWidget(m_ConnectSimpleMode);

        m_StartTrackingSimpleMode = new QPushButton(m_simpleWidget);
        m_StartTrackingSimpleMode->setObjectName(QString::fromUtf8("m_StartTrackingSimpleMode"));
        m_StartTrackingSimpleMode->setMinimumSize(QSize(70, 50));

        horizontalLayout_25->addWidget(m_StartTrackingSimpleMode);

        horizontalSpacer_21 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_25->addItem(horizontalSpacer_21);

        m_advancedUI = new QPushButton(m_simpleWidget);
        m_advancedUI->setObjectName(QString::fromUtf8("m_advancedUI"));
        m_advancedUI->setMinimumSize(QSize(70, 50));

        horizontalLayout_25->addWidget(m_advancedUI);


        gridLayout_4->addLayout(horizontalLayout_25, 0, 0, 1, 1);

        layoutWidget_3 = new QWidget(Logging);
        layoutWidget_3->setObjectName(QString::fromUtf8("layoutWidget_3"));
        layoutWidget_3->setGeometry(QRect(350, 20, 282, 25));
        horizontalLayout_7 = new QHBoxLayout(layoutWidget_3);
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        horizontalLayout_7->setContentsMargins(0, 0, 0, 0);
        m_LoggedFramesLimit = new QSpinBox(Logging);
        m_LoggedFramesLimit->setObjectName(QString::fromUtf8("m_LoggedFramesLimit"));
        m_LoggedFramesLimit->setGeometry(QRect(310, 70, 49, 20));
        m_LoggedFramesLimit->setMinimum(1);
        m_LoggedFramesLimit->setMaximum(9999);
        m_LoggedFramesLimit->setValue(300);
        m_LoggingLimit = new QCheckBox(Logging);
        m_LoggingLimit->setObjectName(QString::fromUtf8("m_LoggingLimit"));
        m_LoggingLimit->setGeometry(QRect(20, 70, 280, 17));
        m_StopLogging = new QPushButton(Logging);
        m_StopLogging->setObjectName(QString::fromUtf8("m_StopLogging"));
        m_StopLogging->setGeometry(QRect(380, 110, 75, 23));
        m_StartLogging = new QPushButton(Logging);
        m_StartLogging->setObjectName(QString::fromUtf8("m_StartLogging"));
        m_StartLogging->setGeometry(QRect(300, 110, 75, 23));
        m_ChooseFile = new QPushButton(Logging);
        m_ChooseFile->setObjectName(QString::fromUtf8("m_ChooseFile"));
        m_ChooseFile->setGeometry(QRect(350, 20, 280, 23));
        label = new QLabel(Logging);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(0, 10, 721, 13));
        m_LoggingFileName = new QLineEdit(Logging);
        m_LoggingFileName->setObjectName(QString::fromUtf8("m_LoggingFileName"));
        m_LoggingFileName->setGeometry(QRect(100, 40, 214, 20));
        label_2 = new QLabel(Logging);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(40, 40, 266, 23));
        AllQTabsWidget->addTab(Logging, QString());
        Options = new QWidget();
        Options->setObjectName(QString::fromUtf8("Options"));
        groupBox_2 = new QGroupBox(Options);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        groupBox_2->setGeometry(QRect(10, 291, 661, 95));
        verticalLayout_15 = new QVBoxLayout(groupBox_2);
        verticalLayout_15->setSpacing(6);
        verticalLayout_15->setContentsMargins(11, 11, 11, 11);
        verticalLayout_15->setObjectName(QString::fromUtf8("verticalLayout_15"));
        m_EnableOpenIGTLinkMicroService = new QCheckBox(groupBox_2);
        m_EnableOpenIGTLinkMicroService->setObjectName(QString::fromUtf8("m_EnableOpenIGTLinkMicroService"));
        m_EnableOpenIGTLinkMicroService->setChecked(true);

        verticalLayout_15->addWidget(m_EnableOpenIGTLinkMicroService);

        label_7 = new QLabel(groupBox_2);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        verticalLayout_15->addWidget(label_7);

        m_OpenIGTLinkDataFormat = new QComboBox(groupBox_2);
        m_OpenIGTLinkDataFormat->addItem(QString());
        m_OpenIGTLinkDataFormat->addItem(QString());
        m_OpenIGTLinkDataFormat->addItem(QString());
        m_OpenIGTLinkDataFormat->addItem(QString());
        m_OpenIGTLinkDataFormat->setObjectName(QString::fromUtf8("m_OpenIGTLinkDataFormat"));

        verticalLayout_15->addWidget(m_OpenIGTLinkDataFormat);

        groupBox_5 = new QGroupBox(Options);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        groupBox_5->setGeometry(QRect(10, 513, 651, 76));
        gridLayout_5 = new QGridLayout(groupBox_5);
        gridLayout_5->setSpacing(6);
        gridLayout_5->setContentsMargins(11, 11, 11, 11);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        showHideToolProjectionCheckBox = new QCheckBox(groupBox_5);
        showHideToolProjectionCheckBox->setObjectName(QString::fromUtf8("showHideToolProjectionCheckBox"));
        showHideToolProjectionCheckBox->setEnabled(true);

        gridLayout_5->addWidget(showHideToolProjectionCheckBox, 0, 0, 1, 1);

        m_toolselector = new QComboBox(groupBox_5);
        m_toolselector->setObjectName(QString::fromUtf8("m_toolselector"));

        gridLayout_5->addWidget(m_toolselector, 0, 1, 1, 1);

        showHideToolAxisCheckBox = new QCheckBox(groupBox_5);
        showHideToolAxisCheckBox->setObjectName(QString::fromUtf8("showHideToolAxisCheckBox"));
        showHideToolAxisCheckBox->setEnabled(false);

        gridLayout_5->addWidget(showHideToolAxisCheckBox, 1, 0, 1, 1);

        m_UpdateRateOptionsGroupBox = new QGroupBox(Options);
        m_UpdateRateOptionsGroupBox->setObjectName(QString::fromUtf8("m_UpdateRateOptionsGroupBox"));
        m_UpdateRateOptionsGroupBox->setGeometry(QRect(10, 50, 671, 134));
        verticalLayout_14 = new QVBoxLayout(m_UpdateRateOptionsGroupBox);
        verticalLayout_14->setSpacing(6);
        verticalLayout_14->setContentsMargins(11, 11, 11, 11);
        verticalLayout_14->setObjectName(QString::fromUtf8("verticalLayout_14"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        m_OptionsUpdateRateLabel = new QLabel(m_UpdateRateOptionsGroupBox);
        m_OptionsUpdateRateLabel->setObjectName(QString::fromUtf8("m_OptionsUpdateRateLabel"));

        horizontalLayout_6->addWidget(m_OptionsUpdateRateLabel);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_5);

        m_UpdateRate = new QSpinBox(m_UpdateRateOptionsGroupBox);
        m_UpdateRate->setObjectName(QString::fromUtf8("m_UpdateRate"));
        m_UpdateRate->setMaximum(100);
        m_UpdateRate->setValue(10);

        horizontalLayout_6->addWidget(m_UpdateRate);


        verticalLayout_14->addLayout(horizontalLayout_6);

        m_UseDifferentUpdateRates = new QCheckBox(m_UpdateRateOptionsGroupBox);
        m_UseDifferentUpdateRates->setObjectName(QString::fromUtf8("m_UseDifferentUpdateRates"));

        verticalLayout_14->addWidget(m_UseDifferentUpdateRates);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        m_OptionsRenderUpdateRateLabel = new QLabel(m_UpdateRateOptionsGroupBox);
        m_OptionsRenderUpdateRateLabel->setObjectName(QString::fromUtf8("m_OptionsRenderUpdateRateLabel"));
        m_OptionsRenderUpdateRateLabel->setEnabled(false);

        horizontalLayout_8->addWidget(m_OptionsRenderUpdateRateLabel);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_3);

        m_RenderUpdateRate = new QSpinBox(m_UpdateRateOptionsGroupBox);
        m_RenderUpdateRate->setObjectName(QString::fromUtf8("m_RenderUpdateRate"));
        m_RenderUpdateRate->setEnabled(false);
        m_RenderUpdateRate->setMinimum(0);
        m_RenderUpdateRate->setMaximum(100);
        m_RenderUpdateRate->setValue(30);

        horizontalLayout_8->addWidget(m_RenderUpdateRate);


        verticalLayout_14->addLayout(horizontalLayout_8);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setSpacing(6);
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        m_OptionsLogUpdateRateLabel = new QLabel(m_UpdateRateOptionsGroupBox);
        m_OptionsLogUpdateRateLabel->setObjectName(QString::fromUtf8("m_OptionsLogUpdateRateLabel"));
        m_OptionsLogUpdateRateLabel->setEnabled(false);

        horizontalLayout_10->addWidget(m_OptionsLogUpdateRateLabel);

        horizontalSpacer_8 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_10->addItem(horizontalSpacer_8);

        m_LogUpdateRate = new QSpinBox(m_UpdateRateOptionsGroupBox);
        m_LogUpdateRate->setObjectName(QString::fromUtf8("m_LogUpdateRate"));
        m_LogUpdateRate->setEnabled(false);
        m_LogUpdateRate->setMinimum(1);
        m_LogUpdateRate->setMaximum(120);
        m_LogUpdateRate->setSingleStep(10);
        m_LogUpdateRate->setValue(60);

        horizontalLayout_10->addWidget(m_LogUpdateRate);


        verticalLayout_14->addLayout(horizontalLayout_10);

        m_DisableAllTimers = new QCheckBox(Options);
        m_DisableAllTimers->setObjectName(QString::fromUtf8("m_DisableAllTimers"));
        m_DisableAllTimers->setGeometry(QRect(10, 27, 161, 17));
        m_OtherOptionsGroupBox = new QGroupBox(Options);
        m_OtherOptionsGroupBox->setObjectName(QString::fromUtf8("m_OtherOptionsGroupBox"));
        m_OtherOptionsGroupBox->setGeometry(QRect(10, 392, 331, 115));
        verticalLayout_12 = new QVBoxLayout(m_OtherOptionsGroupBox);
        verticalLayout_12->setSpacing(6);
        verticalLayout_12->setContentsMargins(11, 11, 11, 11);
        verticalLayout_12->setObjectName(QString::fromUtf8("verticalLayout_12"));
        m_ShowToolQuaternions = new QCheckBox(m_OtherOptionsGroupBox);
        m_ShowToolQuaternions->setObjectName(QString::fromUtf8("m_ShowToolQuaternions"));

        verticalLayout_12->addWidget(m_ShowToolQuaternions);

        m_SimpleUI = new QCheckBox(m_OtherOptionsGroupBox);
        m_SimpleUI->setObjectName(QString::fromUtf8("m_SimpleUI"));

        verticalLayout_12->addWidget(m_SimpleUI);

        label_6 = new QLabel(m_OtherOptionsGroupBox);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        verticalLayout_12->addWidget(label_6);

        m_InverseMode = new QCheckBox(m_OtherOptionsGroupBox);
        m_InverseMode->setObjectName(QString::fromUtf8("m_InverseMode"));

        verticalLayout_12->addWidget(m_InverseMode);

        m_RenderWarningLabel = new QLabel(Options);
        m_RenderWarningLabel->setObjectName(QString::fromUtf8("m_RenderWarningLabel"));
        m_RenderWarningLabel->setEnabled(true);
        m_RenderWarningLabel->setGeometry(QRect(510, 30, 161, 17));
        m_RenderWarningLabel->setTextFormat(Qt::AutoText);
        groupBox = new QGroupBox(Options);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(10, 190, 661, 95));
        verticalLayout_7 = new QVBoxLayout(groupBox);
        verticalLayout_7->setSpacing(6);
        verticalLayout_7->setContentsMargins(11, 11, 11, 11);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        m_ShowTrackingVolume = new QCheckBox(groupBox);
        m_ShowTrackingVolume->setObjectName(QString::fromUtf8("m_ShowTrackingVolume"));
        m_ShowTrackingVolume->setEnabled(true);
        m_ShowTrackingVolume->setChecked(false);

        verticalLayout_7->addWidget(m_ShowTrackingVolume);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        verticalLayout_7->addWidget(label_5);

        m_VolumeSelectionBox = new QComboBox(groupBox);
        m_VolumeSelectionBox->setObjectName(QString::fromUtf8("m_VolumeSelectionBox"));

        verticalLayout_7->addWidget(m_VolumeSelectionBox);

        AllQTabsWidget->addTab(Options, QString());

        subcategories->addWidget(AllQTabsWidget);


        verticalLayout->addLayout(subcategories);


        retranslateUi(SplineVisualisationTPMeasurmentsControls);

        AllQTabsWidget->setCurrentIndex(2);
        m_TrackingToolsWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(SplineVisualisationTPMeasurmentsControls);
    } // setupUi

    void retranslateUi(QWidget *SplineVisualisationTPMeasurmentsControls)
    {
        SplineVisualisationTPMeasurmentsControls->setWindowTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "QmitkTemplate", nullptr));
        textEdit->setHtml(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'MS Shell Dlg 2'; font-size:8.25pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Logs								</p></body></html>", nullptr));
        Show_point_Set->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Start Reading Pointset", nullptr));
        labelWarning->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Please select an image first!", nullptr));
        Stop_point_Set->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Stop Reading Pointset", nullptr));
        pointset_reader_label->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Click on the Button to activivate the Pointset Reader		", nullptr));
        show_splines->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Show Splines ", nullptr));
        AllQTabsWidget->setTabText(AllQTabsWidget->indexOf(threeDsplineInstrumentTracking), QApplication::translate("SplineVisualisationTPMeasurmentsControls", "3D Spline Instrument Tracking", nullptr));
        AllQTabsWidget->setTabText(AllQTabsWidget->indexOf(twoDGeneration), QApplication::translate("SplineVisualisationTPMeasurmentsControls", "2D Spline Generation (Pointset)", nullptr));
        ChooseTrackingPointer->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Choose Tracking Pointer", nullptr));
        Configuration->setTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Configuration", nullptr));
        TrackingTools->setTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Tracking Tools", nullptr));
        label_4->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "ToolStorage:", nullptr));
        m_ToolLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "<none>", nullptr));
        m_AutoDetectTools->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Auto Detection", nullptr));
        m_AddSingleTool->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Add Single Tool", nullptr));
        m_LoadTools->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Load Tool Storage", nullptr));
        m_ResetTools->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Reset", nullptr));
        label_3->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Tracking Control", nullptr));
        m_TrackingControlLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Status: disconnected", nullptr));
        m_ConnectDisconnectButton->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Connect", nullptr));
        m_StartStopTrackingButton->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Start Tracking", nullptr));
        m_TrackingFrozenLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "<html><head/><body><p><span style=\" color:#ff0000;\">Tracking Frozen!</span></p></body></html>", nullptr));
        m_FreezeUnfreezeTrackingButton->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Freeze Tracking", nullptr));
        AllQTabsWidget->setTabText(AllQTabsWidget->indexOf(twoDIGTMeasurement), QApplication::translate("SplineVisualisationTPMeasurmentsControls", "2D Spline Generation (IGTMeasurement)", nullptr));
        m_CsvFormat->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "CSV format", nullptr));
        m_SkipInvalidData->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Skip invalid data", nullptr));
        m_XmlFormat->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "XML format", nullptr));
        groupBox_4->setTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Logging Status", nullptr));
        m_LoggingLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Logging OFF", nullptr));
        m_LoggedFramesLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Logged Frames: 0", nullptr));
        m_ConnectSimpleMode->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Connect", nullptr));
        m_StartTrackingSimpleMode->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Start\n"
"Tracking", nullptr));
        m_advancedUI->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Advanced\n"
"Mode", nullptr));
        m_LoggingLimit->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Limit Number Of Logged Frames:", nullptr));
        m_StopLogging->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Stop Logging", nullptr));
        m_StartLogging->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Start Logging", nullptr));
        m_ChooseFile->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Choose File", nullptr));
        label->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Spline Visualisation Target Point Measurment Controls", nullptr));
        label_2->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Filename:", nullptr));
        AllQTabsWidget->setTabText(AllQTabsWidget->indexOf(Logging), QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Logging", nullptr));
        groupBox_2->setTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Open IGT Link", nullptr));
        m_EnableOpenIGTLinkMicroService->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Enable Open IGT Link MicroService", nullptr));
        label_7->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Select Open IGT Link Data Format:", nullptr));
        m_OpenIGTLinkDataFormat->setItemText(0, QApplication::translate("SplineVisualisationTPMeasurmentsControls", "TRANSFORM", nullptr));
        m_OpenIGTLinkDataFormat->setItemText(1, QApplication::translate("SplineVisualisationTPMeasurmentsControls", "QTDATA", nullptr));
        m_OpenIGTLinkDataFormat->setItemText(2, QApplication::translate("SplineVisualisationTPMeasurmentsControls", "TDATA", nullptr));
        m_OpenIGTLinkDataFormat->setItemText(3, QApplication::translate("SplineVisualisationTPMeasurmentsControls", "POSITION", nullptr));

        groupBox_5->setTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Tool Visualization Options", nullptr));
        showHideToolProjectionCheckBox->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Show Tool Projection", nullptr));
        showHideToolAxisCheckBox->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Show Tool Axis", nullptr));
        m_UpdateRateOptionsGroupBox->setTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Update Rate Options", nullptr));
        m_OptionsUpdateRateLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Update Rate [per second]", nullptr));
        m_UseDifferentUpdateRates->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Use different Render and Log Update Rates", nullptr));
        m_OptionsRenderUpdateRateLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Render Update Rate [fps]", nullptr));
        m_OptionsLogUpdateRateLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Log Update Rate [per second]", nullptr));
        m_DisableAllTimers->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Disable All Timers", nullptr));
        m_OtherOptionsGroupBox->setTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Other Options", nullptr));
        m_ShowToolQuaternions->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Show Tool Quaternions", nullptr));
        m_SimpleUI->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Simple UI", nullptr));
        label_6->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Caution, only for backward compatibility:", nullptr));
        m_InverseMode->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Inverse mode (Quaternions are stored inverse)", nullptr));
        m_RenderWarningLabel->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "<html><head/><body><p align=\"right\"><span style=\" color:#ff0000;\">Rendering Disabled!</span></p></body></html>", nullptr));
        groupBox->setTitle(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Tracking Volume Options", nullptr));
        m_ShowTrackingVolume->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Show Tracking Volume", nullptr));
        label_5->setText(QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Select Model:", nullptr));
        AllQTabsWidget->setTabText(AllQTabsWidget->indexOf(Options), QApplication::translate("SplineVisualisationTPMeasurmentsControls", "Seite", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SplineVisualisationTPMeasurmentsControls: public Ui_SplineVisualisationTPMeasurmentsControls {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SPLINEVISUALISATIONTPMEASURMENTSCONTROLS_H
