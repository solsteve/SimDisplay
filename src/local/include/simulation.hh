// ====================================================================== BEGIN FILE =====
// **                            N M D   S I M U L A T I O N                            **
// =======================================================================================
// **                                                                                   **
// **  Copyright (c) 202y, Stephen W. Soliday                                           **
// **                      stephen.soliday@trncmp.org                                   **
// **                      http://research.trncmp.org                                   **
// **                                                                                   **
// **  -------------------------------------------------------------------------------  **
// **                                                                                   **
// **  This program is free software: you can redistribute it and/or modify it under    **
// **  the terms of the GNU General Public License as published by the Free Software    **
// **  Foundation, either version 3 of the License, or (at your option)                 **
// **  any later version.                                                               **
// **                                                                                   **
// **  This program is distributed in the hope that it will be useful, but WITHOUT      **
// **  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS    **
// **  FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.   **
// **                                                                                   **
// **  You should have received a copy of the GNU General Public License along with     **
// **  this program. If not, see <http://www.gnu.org/licenses/>.                        **
// **                                                                                   **
// ----- Modification History ------------------------------------------------------------
//
/** @brief  Abstract Simulation.
 *  @file   simulation.hh
 *  @author Stephen W. Soliday
 *  @date   2026-Oct-17
 *
 *  Provides the interface for the abstract simulation.
 */
// =======================================================================================


#ifndef __NMD_SIMULATION_HH
#define __NMD_SIMULATION_HH


#include <wx/wx.h>
#include <wx/timer.h>

#include <status_text.hh>
#include <display_panel.hh>
#include <toggle_button.hh>
#include <configuration.hh>

#include <Thread.hh>
#include <TLogger.hh>


namespace nmd {

// =======================================================================================
class Simulation : public Thread, ToggleButton::Listener {
  // -------------------------------------------------------------------------------------
 public:
  Simulation           ();
  virtual ~Simulation  ();

  Configuration*        getConfiguration       ();
  StatusText*           getStatusText          ();
  int                   getNumberOfButtons     () const;
  wxAnyButton*          getButton              (wxPanel* parent, const int n);

  virtual DisplayPanel* getDisplayPanel        (wxPanel* parent)              = 0;

  virtual void          runProcess             ()                             = 0;

  virtual wxAnyButton*  getMoreButtons         (wxPanel* parent, const int n) = 0;
  virtual int           getMoreNumberOfButtons () const                       = 0;

  virtual void          run                    ();
  void                  quitSim                (wxCommandEvent&);

  void                  init                   ();

 protected:

  Configuration* config;      //< pointer to the configuration.
  StatusText*    statusText;  //< pointer to the shared status text collection.

  bool proc_running;

  TLOGGER_HEADER(logger);

  EMPTY_PROTOTYPE(Simulation);

  void         firstPress (const int id);
  void         on         (const int id);
  void         off        (const int id);

  virtual void onInit     () = 0;


}; // end class Simulation


}; // end namespace nmd


#endif


// =======================================================================================
// **                            N M D   S I M U L A T I O N                            **
// ======================================================================== END FILE =====
