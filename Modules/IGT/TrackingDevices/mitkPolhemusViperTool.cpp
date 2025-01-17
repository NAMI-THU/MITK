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

#include "mitkPolhemusViperTool.h"

mitk::PolhemusViperTool::PolhemusViperTool()
  : TrackingTool(),
    m_ToolPort(-1),
    m_DistortionLevel(DistortionLevel::UNDEFINED)
{
}

mitk::PolhemusViperTool::~PolhemusViperTool(void)
{
}

void mitk::PolhemusViperTool::SetToolPort(int _ToolPort)
{
  this->m_ToolPort = _ToolPort;
}

int mitk::PolhemusViperTool::GetToolPort()
{
  return this->m_ToolPort;
}

void mitk::PolhemusViperTool::SetDistortionLevel(const int level)
{
  if ((level < 85) && (level>=0))
  {
    m_DistortionLevel = DistortionLevel::NO_DISTORTION;
  }
  else if ((level < 170) && (level>=85))
  {
    m_DistortionLevel = DistortionLevel::MINOR_DISTORTION;
  }
  else if ((level < 256) && (level>=170))
  {
    m_DistortionLevel = DistortionLevel::SIGNIFICANT_DISTORTION;
  }
  else
  {
    m_DistortionLevel = DistortionLevel::UNDEFINED;
  }
  if (m_DistortionLevel == DistortionLevel::NO_DISTORTION)
  {
    this->SetDataValid(true);
  }
  else
  {
    this->SetDataValid(false);
  }
}

mitk::PolhemusViperTool::DistortionLevel mitk::PolhemusViperTool::GetDistortionLevel() const
{
  return m_DistortionLevel;
}
