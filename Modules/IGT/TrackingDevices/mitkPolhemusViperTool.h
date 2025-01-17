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

#ifndef MITKPolhemusViperTOOL_H_HEADER_INCLUDED_
#define MITKPolhemusViperTOOL_H_HEADER_INCLUDED_

#include <mitkPolhemusViperInterface.h>
#include <mitkTrackingTool.h>
//#include <itkFastMutexLock.h>

namespace mitk
{
  class PolhemusViperTrackingDevice;
  /** Documentation:
  *   \brief  An object of this class represents a tool of a Polhemus Viper tracking device.
  *           A tool has to be added to a tracking device which will then
  *           continuously update the tool coordinates.
  *   \ingroup IGT
  */
  class MITKIGT_EXPORT PolhemusViperTool : public TrackingTool
  {
  public:
    friend class PolhemusViperTrackingDevice;
    mitkClassMacro(PolhemusViperTool, TrackingTool);

    enum DistortionLevel
    {
      UNDEFINED, ///< Distortion level is not determined.
      NO_DISTORTION, ///< System operational with a good quality magnetic signal.
      MINOR_DISTORTION, ///< System operational with a marginal magnetic signal.
      SIGNIFICANT_DISTORTION ///< System operational with a poor magnetic signal.
    };

    /**
    * \brief Sets the port of the tool. (e.g. 1 for port "SENS 1" etc.)
    */
    virtual void SetToolPort(int _ToolPort);

    /**
    * \brief Sets the port of the tool. (e.g. 1 for port "SENS 1" etc.)
    */
    virtual int GetToolPort();

    /**
     * \brief Sets the distortion level by mapping the integer value (read from the response frame) to the corresponding enumeration literal.
     *
     * According to the Polhemus Viper documentation the distortion level is defined between 0 and 255
     *
     * For further processing the distortion level is translated to the following enumeration:
     * 0-84: NO_DISTORTION
     * 85-169: MINOR_DISTORTION
     * 170-255: SIGNIFICANT_DISTORTION
     * -1: UNDEFINED
     *
     * \param level The distortion level represented as a parameter beteen 0 and 255.
     */
    void SetDistortionLevel(const int level);

    /**
     * \brief Returns the distortion level.
     * \return The distortion level. UNDEFINED, if distortion level is not determined.
     */
    DistortionLevel GetDistortionLevel() const;

  protected:
    itkFactorylessNewMacro(Self)
    itkCloneMacro(Self)
    PolhemusViperTool();
    virtual ~PolhemusViperTool();

    //This is the port, on which the tool is connected. It is identical with the "ToolIdentifier" set on NavigationDataTools.
    //If tool is connected on port "SENS 2", the m_ToolPort is 2 etc.
    int m_ToolPort;

    DistortionLevel m_DistortionLevel;
  };
}//mitk
#endif // MITKPolhemusViperTOOL_H_HEADER_INCLUDED_
