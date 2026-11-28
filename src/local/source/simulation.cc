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
 *  @file   simulation.cc
 *  @author Stephen W. Soliday
 *  @date   2026-Oct-17
 *
 *  Provides the methods for the abstract simulation.
 */
// =======================================================================================


#include <simulation.hh>


TLOGGER_REFERENCE(nmd::Simulation, logger);


// =======================================================================================
/**Constructor.
 * @param cfg pointer to shared configuration.
 */
// ---------------------------------------------------------------------------------------
nmd::Simulation::Simulation() :
    config{nullptr},
    statusText{nullptr},
    proc_running{false}
{
  // -------------------------------------------------------------------------------------
  config     = new nmd::Configuration();

  config->set("appTitle", "App");
  config->set("simulation",   static_cast<void*>(this));
  config->set("numRows",       768);
  config->set("numColumns",   1024);
  config->set("numStatLines",    1);
  config->set("delay",           2);

  config->addSub("uiColors");

  Configuration& ui = config->getSub("uiColors");

  std::string WHITE {"#ffffff"};
  std::string GRAY1 {"#dddddd"};
  std::string GRAY2 {"#444444"};
  std::string BLACK {"#000000"};

  ui.set("mainFrame",     BLACK);
  ui.set("northPanel",    GRAY2);
  ui.set("centerPanel",   GRAY2);
  ui.set("southPanel",    GRAY2);
  ui.set("linesPanel",    GRAY2);
  ui.set("controlPanel",  GRAY1);
  ui.set("displayPanel",  "#0000ff");
  ui.set("startButtonFG", "#ffffff");
  ui.set("startButtonBG", "#008800");
  ui.set("quitButtonFG",  "#000000");
  ui.set("quitButtonBG",  "#ffff00");
}

// =======================================================================================
// ---------------------------------------------------------------------------------------
void nmd::Simulation::init() {
  // -------------------------------------------------------------------------------------
  statusText = new nmd::StatusText(config->getInteger("numStatLines"));

  onInit();
}


// =======================================================================================
/** Destructor.
 */
// ---------------------------------------------------------------------------------------
nmd::Simulation::~Simulation() {
  // -------------------------------------------------------------------------------------
  delete statusText;
}

// =======================================================================================
// ---------------------------------------------------------------------------------------
nmd::Configuration* nmd::Simulation::getConfiguration() {
  // -------------------------------------------------------------------------------------
  return config;
};

// =======================================================================================
/** Get Status Text.
 * @return pointer to status text.
 */
// ---------------------------------------------------------------------------------------
nmd::StatusText* nmd::Simulation::getStatusText() {
  // -------------------------------------------------------------------------------------
  return statusText;
}


// =======================================================================================
/** Get number of buttons.
 * @return number of nuttons.
 */
// ---------------------------------------------------------------------------------------
int nmd::Simulation::getNumberOfButtons() const {
  // -------------------------------------------------------------------------------------
  return 2 + getMoreNumberOfButtons();
}


// =======================================================================================
/** Get a button.
 * @param     parent pointer to parent panel.
 * @param[in] n      button index.
 * @return pointer to button instance.
 */
// ---------------------------------------------------------------------------------------
wxAnyButton* nmd::Simulation::getButton(wxPanel* parent, const int n) {
  // -------------------------------------------------------------------------------------
  if (n==0) {
    ToggleButton* tb = new ToggleButton(parent, 42);
    tb->setListener(this);
    return tb;
  }

  wxAnyButton* mb = getMoreButtons(parent, n);
  if (mb) { return mb; }

  if (n == 1 + getMoreNumberOfButtons()) {
    wxButton* quitButton  = new wxButton(parent, wxID_ANY, "QUIT");
    quitButton->SetForegroundColour(wxColour(config->getSub("uiColors").getString("quitButtonFG")));
    quitButton->SetBackgroundColour(wxColour(config->getSub("uiColors").getString("quitButtonBG")));
    quitButton->Bind(wxEVT_BUTTON, &Simulation::quitSim, this);
    return quitButton;
  }

  logger.error("Control panel only has %d buttons", this->getNumberOfButtons());
  return nullptr;
}


// =======================================================================================
/** Run on first press.
 * @param[in] id sender id number.
 */
// ---------------------------------------------------------------------------------------
void nmd::Simulation::firstPress(const int id) {
  // -------------------------------------------------------------------------------------
  logger.debug("Simulation:  firstPress (%d)", id);
  this->start();

  static_cast<wxTimer*>(config->getObject("refreshTimer"))->Start(33);
}


// =======================================================================================
/** Start Inner Loop.
 * @param[in] id sender id number.
 */
// ---------------------------------------------------------------------------------------
void nmd::Simulation::on(const int id) {
  // -------------------------------------------------------------------------------------
  logger.debug("Simulation:  on  (%d)", id);
  proc_running = true;
}


// =======================================================================================
/** Stop Inner Loop.
 * @param[in] id sender id number.
 */
// ---------------------------------------------------------------------------------------
void nmd::Simulation::off(const int id) {
  // -------------------------------------------------------------------------------------
  logger.debug("Simulation:  off (%d)", id);
  proc_running = false;
}


// =======================================================================================
/** Signal Stop.
 */
// ---------------------------------------------------------------------------------------
void nmd::Simulation::quitSim(wxCommandEvent&) {
  // -------------------------------------------------------------------------------------
  proc_running = false;
  this->stop();
  logger.debug("Stop Thread Requested");
}


// =======================================================================================
/** Thread loop.
 */
// ---------------------------------------------------------------------------------------
void nmd::Simulation::run() {
  // -------------------------------------------------------------------------------------
  logger.debug("Start Thread");

  while(running_ && !stop_requested_) {
    if (proc_running) {
      runProcess();
    }
  }

  logger.debug("End Thread");
}


// =======================================================================================
// **                            N M D   S I M U L A T I O N                            **
// ======================================================================== END FILE =====
