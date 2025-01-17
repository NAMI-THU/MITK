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

#include "mitkPolhemusViperInterface.h"
#include "mitkTestingMacros.h"
#include "mitkStandardFileLocations.h"
#include <mitkIGTConfig.h>

// Testing
#include "mitkTestingMacros.h"
#include "mitkTestFixture.h"

class mitkPolhemusViperTrackingDeviceHardwareTestSuite : public mitk::TestFixture
{
  CPPUNIT_TEST_SUITE(mitkPolhemusViperTrackingDeviceHardwareTestSuite);
  // Test the append method
  MITK_TEST(testInterface);
  CPPUNIT_TEST_SUITE_END();


public:
  void setUp() override
  {

  }
  void tearDown() override
  {

  }

  void testInterface()
  {
    mitk::PolhemusViperInterface::Pointer myInterface = mitk::PolhemusViperInterface::New();
    CPPUNIT_ASSERT_MESSAGE("Testing connection.", myInterface->Connect());
    CPPUNIT_ASSERT_MESSAGE("Start tracking.", myInterface->StartTracking());

    CPPUNIT_ASSERT_MESSAGE("Tracking 20 frames ...", true);
    for (int i = 0; i < 20; i++)
    {
      std::vector<mitk::PolhemusViperInterface::trackingData> lastFrame = myInterface->GetLastFrame();
      MITK_INFO << "Frame " << i;
      for (size_t j = 0; j < lastFrame.size(); j++)
      {
        MITK_INFO << "[" << j << "]" << " Pos: " << lastFrame.at(j).pos << " Rot: " << lastFrame.at(j).rot << " DistortionLevel: " << lastFrame.at(j).distortionLevel;
      }
    }

  }

};

MITK_TEST_SUITE_REGISTRATION(mitkPolhemusViperTrackingDeviceHardware)
