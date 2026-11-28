// ====================================================================== BEGIN FILE =====
// **                                  A P P   M A I N                                  **
// =======================================================================================
// **                                                                                   **
// **  Copyright (c) 2026, Stephen W. Soliday                                           **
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
/** @brief  Demonstration main app.
 *  @file   app_main.cc
 *  @author Stephen W. Soliday
 *  @date   2026-Oct-15
 *
 *  Provides the interface an methods for a demonstration of the SimDisplay.
 */
// =======================================================================================

#include <alpha_demo.hh>
#include <object_demo.hh>
#include <simulation.hh>
#include <entry_point.hh>

#include <TLogger.hh>


// =======================================================================================
int main( int argc, char *argv[], char ** ) {
  // -------------------------------------------------------------------------------------
  TLOGGER_INSTANCE(logger);
  logger.setConsoleLevel(TLogger::DEBUG);

  // allocate the simulation
#if (0)
  nmd::Simulation* sim = new nmd::AlphaDemo();
#else
  nmd::Simulation* sim = new nmd::ObjectDemo();
#endif

  // setup the configuration
  nmd::Configuration* cfg = sim->getConfiguration();

  cfg->set("numStatLines",   3);

  // setup the sim specific configuration
#if (0)
  cfg->set("appTitle",     "Conway's Game of Life");
  cfg->set("numRows",      128);
  cfg->set("numColumns",   128);
  cfg->set("scale",          4);
#else
  cfg->set("appTitle",     "Bouncing Ball");
  cfg->set("numRows",      512);
  cfg->set("numColumns",   512);
  cfg->getSub("world").set("llx", -100.0);
  cfg->getSub("world").set("lly", -100.0);
  cfg->getSub("world").set("urx",  100.0);
  cfg->getSub("world").set("ury",  100.0);
#endif

  sim->init();

  // set the Configuration/context
  nmd::EntryPoint::SetStartupConfiguration(cfg);

  logger.debug("GUI start");
  int result = wxEntry(argc, argv);

  return result;
}


// =======================================================================================
// **                                                             **
// ======================================================================== END FILE =====
