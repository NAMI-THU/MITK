/*===================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center,
Division of Medical and Biological Informatics.
All rights reserved.

This software is distributed WITHOUT ANY WARRANTY; without
even the implied warranty of MERCHANTABILITY or FITNESS FOR
A PARTICULAR PURPOSE.

See LICENSE.txt or http://www.mitk.org for details.

===================================================================*/

#ifndef QmitkPolhemusViperTrackerWidget_H
#define QmitkPolhemusViperTrackerWidget_H

#include "ui_QmitkPolhemusViperTrackerWidget.h"

#include "QmitkAbstractTrackingDeviceWidget.h"
#include <mitkPolhemusViperTrackingDevice.h>


/** Documentation:
 *   \brief Implementation of a configuration widget for Polhemus Viper Tracking Devices.
 *
 *   \ingroup IGTUI
 */
class MITKIGTUI_EXPORT QmitkPolhemusViperTrackerWidget : public QmitkAbstractTrackingDeviceWidget
{
  Q_OBJECT // this is needed for all Qt objects that should have a MOC object (everything that derives from QObject)

public:
  static const std::string VIEW_ID;

  QmitkPolhemusViperTrackerWidget(QWidget* parent = 0, Qt::WindowFlags f = 0);
  ~QmitkPolhemusViperTrackerWidget();

  virtual void Initialize();

signals:

  protected slots :
    void on_m_hemisphereTracking_clicked();
    void on_m_ToggleHemisphere_clicked();
    void on_m_SetHemisphere_clicked();
    void on_m_GetHemisphere_clicked();
    void on_m_AdjustHemisphere_clicked();
    void on_m_AdvancedSettings_clicked();
    void on_m_ToggleToolTipCalibration_clicked();

private:

  /// \brief Creation of the connections
  void CreateConnections();

  void CreateQtPartControl(QWidget *parent);

  void SetAdvancedSettingsEnabled(bool _enable);

  int GetSelectedToolIndex();

protected:
  virtual QmitkPolhemusViperTrackerWidget* Clone(QWidget* parent) const;

  Ui::QmitkPolhemusViperTrackerWidget* m_Controls;

  mitk::PolhemusViperTrackingDevice::Pointer m_TrackingDevice;

public:
  virtual mitk::TrackingDevice::Pointer GetTrackingDevice();
  /**
  * \brief This function is called, when in the TrackingToolboxView "Connect" was clicked and the device is successful connected.
  * Can e.g. be used to activate options of a tracking device only when it is connected.
  */
  virtual void OnConnected( bool _success);
  /**
  * \brief This function is called, when in the TrackingToolboxView "Disconnect" was clicked and the device is successful disconnected.
  * Can e.g. be used to activate/disactivate options of a tracking device.
  */
  virtual void OnDisconnected(bool _success);
  /**
  * \brief This function is called, when in the TrackingToolboxView "Start Tracking" was clicked and the device successfully started tracking.
  * Can e.g. be used to activate options of a tracking device only when tracking is started.
  */
  virtual void OnStartTracking(bool _success);
  /**
  * \brief This function is called, when anything in the ToolStorage changed, e.g. AddTool or EditTool.
  * ServiceListener is connected in the QmitkMITKIGTTrackingToolboxView.
  */
  virtual void OnToolStorageChanged();

};
#endif
