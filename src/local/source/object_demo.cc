// ====================================================================== BEGIN FILE =====
// **                               O B J E C T   D E M O                               **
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
/** @brief  Object Demo.
 *  @file   object_demo.cc
 *  @author Stephen W. Soliday
 *  @date   2026-Nov-27
 *
 *  Provides the methods for a grid display based simulation.
 */
// =======================================================================================


#include <object_demo.hh>

#include <Dice.hh>
#include <appleII_pallet.hh>
#include <drawable_display.hh>

// =======================================================================================
nmd::Ball::Ball(const vec2& v, const real8_t r) :
    DrawableCircle(v, r) {
  // -------------------------------------------------------------------------------------
}


// =======================================================================================
nmd::Ball::~Ball() {
  // -------------------------------------------------------------------------------------
}


// =======================================================================================
/** Set Reference Position.
 * @param[in] v real world position.
 *
 * Set the real world coordinate position of the drawable's refence point
 */
// ---------------------------------------------------------------------------------------
inline void  nmd::Ball::setVel (const vec2& v) {
  // -------------------------------------------------------------------------------------
  vel_xy.copy(v);
}

// =======================================================================================
// ---------------------------------------------------------------------------------------
inline vec2& nmd::Ball::getVel () {
  // -------------------------------------------------------------------------------------
  return vel_xy;
}


// =======================================================================================
/**
 * @param[in] dt delta time in seconds.
 */
// ---------------------------------------------------------------------------------------
void nmd::Ball::update(const real8_t dt, const vec2& mn, const vec2& mx) {
  // -------------------------------------------------------------------------------------
  pos_xy.x += vel_xy.x * dt;
  pos_xy.y += vel_xy.y * dt;

  if (pos_xy.x < mn.x) {
    pos_xy.x = mn.x;
    vel_xy.x = -vel_xy.x;
  }

  if (pos_xy.x > mx.x) {
    pos_xy.x = mx.x;
    vel_xy.x = -vel_xy.x;
  }

  if (pos_xy.y > mn.y) {
    pos_xy.y = mn.y;
    vel_xy.y = -vel_xy.y;
  }

  if (pos_xy.y < mx.y) {
    pos_xy.y = mx.y;
    vel_xy.y = -vel_xy.y;
  }
}

// =======================================================================================
std::string nmd::Ball::debug() {
  return StringTool::format("(%g,%g) <- {%g,%g}",
                            pos_xy.x, pos_xy.y,
                            vel_xy.x, vel_xy.y );
}


// =======================================================================================
/** Constructor.
 * @param cfg pointer to shared configuration.
 */
// ---------------------------------------------------------------------------------------
nmd::ObjectDemo::ObjectDemo() :
    Simulation(),
    delay{1},
    scaler{nullptr},
    pallet{nullptr},
    ball{nullptr}
{
  // -------------------------------------------------------------------------------------
  Dice::getInstance().seed_set();

  pallet = new AppleII_Pallet();

  config->addSub("world");
}


// =======================================================================================
/** Destructor.
 */
// ---------------------------------------------------------------------------------------
nmd::ObjectDemo::~ObjectDemo() {
  // -------------------------------------------------------------------------------------
  delete pallet;
  delete scaler;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
void nmd::ObjectDemo::onInit() {
  // -------------------------------------------------------------------------------------
  Configuration& world = config->getSub("world");

  delay = config->getInteger("delay");

  scaler = new Scaler();

  scaler->set(world.getReal("llx"),
              world.getReal("lly"),
              world.getReal("urx"),
              world.getReal("ury"),
              config->getInteger("numRows"),
              config->getInteger("numColumns"));

  ball = new nmd::Ball({0.0, 0.0}, 10.0);
}





// =======================================================================================
/** Number of buttons.
 * @return number of available buttons.
 */
// ---------------------------------------------------------------------------------------
int nmd::ObjectDemo::getMoreNumberOfButtons() const {
  // -------------------------------------------------------------------------------------
  return 2;
}


// =======================================================================================
/** Get Buttons.
 * @param parent pointer to the parent panel.
 * @param n      button index.
 * @return pointer to a new button instance.
 */
// ---------------------------------------------------------------------------------------
wxAnyButton* nmd::ObjectDemo::getMoreButtons(wxPanel* parent, const int n) {
  // -------------------------------------------------------------------------------------
  Configuration& ui = config->getSub("uiColors");

  if (n==1) {
    wxButton* quitButton  = new wxButton(parent, wxID_ANY, "Object");
    quitButton->SetForegroundColour(wxColour(ui.getString("quitButtonFG")));
    quitButton->SetBackgroundColour(wxColour(ui.getString("quitButtonBG")));
    return quitButton;
  }

  if (n==2) {
    wxButton* quitButton  = new wxButton(parent, wxID_ANY, "Beta");
    quitButton->SetForegroundColour(wxColour(ui.getString("quitButtonFG")));
    quitButton->SetBackgroundColour(wxColour(ui.getString("quitButtonBG")));
    return quitButton;
  }

  return nullptr;
}


// =======================================================================================
/** Create a DisplayPanel.
 * @param parent pointer to the parent panel.
 * @return pointer to a new DisplayPanel.
 */
// ---------------------------------------------------------------------------------------
nmd::DisplayPanel* nmd::ObjectDemo::getDisplayPanel(wxPanel* parent) {
  // -------------------------------------------------------------------------------------

  nmd::DrawableDisplay*  drwDsp = new nmd::DrawableDisplay(parent, pallet, scaler);

  drwDsp->add(ball);

  nmd::DisplayPanel* dp = dynamic_cast<nmd::DisplayPanel*>(drwDsp);

  dp->SetMinSize(wxSize(config->getInteger("numColumns"),
                        config->getInteger("numRows")));
  dp->SetBackgroundColour(wxColour(config->getSub("uiColors").getString("displayPanel")));

  scaler->setDevice(config->getInteger("numColumns"),
                    config->getInteger("numRows"));

  return dp;
}








// =======================================================================================
/** Seed the simulation.
 * @param A     pointer to the grid.
 * @param n     number of live cells.
 * @param dead  color index for dead cell.
 * @param alive color index for live cell.
 */
// ---------------------------------------------------------------------------------------
void nmd::ObjectDemo::seed() {
  // -------------------------------------------------------------------------------------
  Dice& dd = Dice::getInstance();
  
  const real8_t x1  = scaler->getX1();
  const real8_t y1  = scaler->getY1();
  const real8_t x2  = scaler->getX2();
  const real8_t y2  = scaler->getY2();
  const real8_t rad = ball->getRadius();

  const real8_t dx = x2 - x1 - 2.0*rad;
  const real8_t dy = y2 - y1 - 2.0*rad;

  const real8_t x = dd.uniform() * dx + x1;
  const real8_t y = dd.uniform() * dy + y1;

  const real8_t vx = dd.uniform() * 1.0;
  const real8_t vy = dd.uniform() * 1.0;

  ball->setRef({x,y});
  ball->setVel({vx,vy});

  logger.info(ball->debug());
}




// =======================================================================================
/** Main Simulation Loop.
 */
// ---------------------------------------------------------------------------------------
void nmd::ObjectDemo::runProcess() {
  // -------------------------------------------------------------------------------------
  logger.debug("  Seed bounce");
  seed();
  Thread::msleep(500);

  logger.debug("  Run life");
  while(proc_running) {
    ball->update(10, scaler->getMin(), scaler->getMax());

    Thread::msleep(300);
  }

  logger.debug("  End bounce");
}

// =======================================================================================
// **                               O B J E C T   D E M O                               **
// ======================================================================== END FILE =====
