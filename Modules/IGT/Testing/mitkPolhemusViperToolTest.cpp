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

// Testing
#include "mitkTestFixture.h"
#include "mitkTestingMacros.h"

#include "mitkPolhemusViperTool.h"
#include "mitkPolhemusViperTrackingDevice.h"

// VTK includes
#include <vtkDebugLeaks.h>

class mitkPolhemusViperToolTestSuite : public mitk::TestFixture
{
  CPPUNIT_TEST_SUITE(mitkPolhemusViperToolTestSuite);

  MITK_TEST(DefaultConstructor);
  MITK_TEST(GetToolPort_SetToolPortTwo_ReturnsToolPortTwo);
  MITK_TEST(GetDistortionLevel_SetLevelZero_ReturnsNoDistortion);
  MITK_TEST(GetDistortionLevel_SetLevelEightyFour_ReturnsNoDistortion);
  MITK_TEST(GetDistortionLevel_SetLevelEightFive_ReturnsMinorDistortion);
  MITK_TEST(GetDistortionLevel_SetLevelHundredSixtyNine_ReturnsMinorDistortion);
  MITK_TEST(GetDistortionLevel_SetLevelHundretSeventy_ReturnsSignificantDistortion);
  MITK_TEST(GetDistortionLevel_SetLevelTwoHundredFiftyFive_ReturnsSignificantDistortion);
  MITK_TEST(GetDistortionLevel_SetLevelInvalidNegative_ReturnsUndefined);
  MITK_TEST(GetDistortionLevel_SetLevelInvalidPositive_ReturnsUndefined);

  CPPUNIT_TEST_SUITE_END();

private:
  mitk::PolhemusViperTrackingDevice::Pointer m_Device;
  mitk::PolhemusViperTool::Pointer m_Tool;

public:
  void setUp() override
  {
    m_Device = mitk::PolhemusViperTrackingDevice::New();
    m_Device->AddTool("Sensor-1", 1);
    m_Tool = dynamic_cast<mitk::PolhemusViperTool*>(m_Device->GetTool(0));
  }

  void tearDown() override
  {
    m_Tool = nullptr;
    m_Device = nullptr;
  }

  void DefaultConstructor()
  {
    CPPUNIT_ASSERT_EQUAL(1, m_Tool->GetToolPort());
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::UNDEFINED, m_Tool->GetDistortionLevel());
  }

  void GetToolPort_SetToolPortTwo_ReturnsToolPortTwo()
  {
    m_Tool->SetToolPort(2);
    CPPUNIT_ASSERT_EQUAL(2, m_Tool->GetToolPort());
  }

  void GetDistortionLevel_SetLevelZero_ReturnsNoDistortion()
  {
    m_Tool->SetDistortionLevel(0);
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::NO_DISTORTION, m_Tool->GetDistortionLevel());
  }

  void GetDistortionLevel_SetLevelEightyFour_ReturnsNoDistortion()
  {
    m_Tool->SetDistortionLevel(84);
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::NO_DISTORTION, m_Tool->GetDistortionLevel());
  }

  void GetDistortionLevel_SetLevelEightFive_ReturnsMinorDistortion()
  {
    m_Tool->SetDistortionLevel(85);
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::MINOR_DISTORTION, m_Tool->GetDistortionLevel());
  }

  void GetDistortionLevel_SetLevelHundredSixtyNine_ReturnsMinorDistortion()
  {
    m_Tool->SetDistortionLevel(169);
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::MINOR_DISTORTION, m_Tool->GetDistortionLevel());
  }

  void GetDistortionLevel_SetLevelHundretSeventy_ReturnsSignificantDistortion()
  {
    m_Tool->SetDistortionLevel(170);
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::SIGNIFICANT_DISTORTION, m_Tool->GetDistortionLevel());
  }

  void GetDistortionLevel_SetLevelTwoHundredFiftyFive_ReturnsSignificantDistortion()
  {
    m_Tool->SetDistortionLevel(255);
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::SIGNIFICANT_DISTORTION, m_Tool->GetDistortionLevel());
  }

  void GetDistortionLevel_SetLevelInvalidNegative_ReturnsUndefined()
  {
    m_Tool->SetDistortionLevel(-1);
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::UNDEFINED, m_Tool->GetDistortionLevel());
  }

  void GetDistortionLevel_SetLevelInvalidPositive_ReturnsUndefined()
  {
    m_Tool->SetDistortionLevel(256);
    CPPUNIT_ASSERT_EQUAL(mitk::PolhemusViperTool::DistortionLevel::UNDEFINED, m_Tool->GetDistortionLevel());
  }

};

MITK_TEST_SUITE_REGISTRATION(mitkPolhemusViperTool)
