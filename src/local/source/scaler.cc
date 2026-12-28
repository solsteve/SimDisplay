// ====================================================================== BEGIN FILE =====
// **                                    S C A L E R                                    **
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
/** @brief  Scaler.
 *  @file   scalse.cc
 *  @author Stephen W. Soliday
 *  @date   2026-Nov-15
 *
 *  Provides the methods for scaler to convert between world and device coordinates.
 */
// =======================================================================================


#include <scaler.hh>

TLOGGER_REFERENCE(nmd::Scaler, logger);


// =======================================================================================
nmd::Scaler::Scaler() :
    cOff{6.4e1}, cScl{6.4e1},
    rOff{6.4e1}, rScl{6.4e1},
    state(), lastState(),
    min_pos{-1.0e0, -1.0e0}, max_pos{1.0e0,1.0e0}
{
  // -------------------------------------------------------------------------------------
  //compile();
}


// =======================================================================================
nmd::Scaler::~Scaler() {
  // -------------------------------------------------------------------------------------
}


// =======================================================================================
void nmd::Scaler::setWorld(const real8_t llx, const real8_t lly,
                           const real8_t urx, const real8_t ury) {
  // -------------------------------------------------------------------------------------
  state.x1 = llx;    state.y1 = lly;
  state.x2 = urx;    state.y2 = ury;

  compile();
}


// =======================================================================================
void nmd::Scaler::setDevice(const int height, const int width) {
  // -------------------------------------------------------------------------------------
  state.nr = height;
  state.nc = width;

  compile();
}

// =======================================================================================
void nmd::Scaler::set(const real8_t llx, const real8_t lly,
                      const real8_t urx, const real8_t ury,
                      const int height, const int width) {
  // -------------------------------------------------------------------------------------
  state.x1 = llx;    state.y1 = lly;
  state.x2 = urx;    state.y2 = ury;
  state.nc = width;  state.nr = height;

  compile();
}


// =======================================================================================
int nmd::Scaler::length(const real8_t dx) {
  // -------------------------------------------------------------------------------------
  return (int)floor(cScl * dx + D_HALF);
}


// =======================================================================================
nmd::RowCol nmd::Scaler::RC(const vec2 pos) {
  // -------------------------------------------------------------------------------------
  return {
    (int)floor(rOff + pos.y * rScl + D_HALF),
    (int)floor(cOff + pos.x * cScl + D_HALF)
  };
};


// =======================================================================================
int nmd::Scaler::compile() {
  // -------------------------------------------------------------------------------------
  int rv = 0;

  if (state.notEqual(lastState)) {
      logger.warn("Compile");
      const real8_t dx = state.x2 - state.x1;
      const real8_t dy = state.y2 - state.y1;
      const real8_t dc = static_cast<real8_t>(state.nc);
      const real8_t dr = static_cast<real8_t>(state.nr);

      const real8_t Aw = dy / dx;
      const real8_t Ad = dr / dc;

      // ----- match Y with Rows -------------------------------
      if (Aw > Ad) {
        //logger.info("Match Y with Rows %g > %g", Aw, Ad);

        rScl = -dr / dy;
        rOff = -state.y2*rScl;

        const real8_t dc2 = dr / Aw;
        const real8_t buf = (dc - dc2) / 2.0;

        cScl =  dc2 / dx;
        cOff = buf - state.x1*cScl;
        rv = 1;
      } else {


        // ----- match X with Columns ----------------------------
        if (Aw < Ad) {
          //logger.info("Match X with Columns %g < %g", Aw, Ad);

          cScl =  dc / dx;
          cOff = -state.x1*cScl;

          const real8_t dr2 = Aw * dc;
          const real8_t buf = (dr - dr2) / 2.0;

          rScl = -dr2 / dy;
          rOff = buf - state.y2*rScl;
          rv = -1;
        } else {

          // ----- direct scale -----------------------------------
          //logger.info("Direct Scale %g = %g", Aw, Ad);

          cScl =  dc / dx;
          cOff = -state.x1*cScl;

          rScl = -dr / dy;
          rOff = -state.y2*rScl;
        }
      }


      min_pos.x = -cOff / cScl;
      min_pos.y = -rOff / rScl;

      max_pos.x = (dc - cOff) / cScl;
      max_pos.y = (dr - rOff) / rScl;
      lastState.copy(state);
  }

  return rv;
}


// =======================================================================================
// **                                    S C A L E R                                    **
// ======================================================================== END FILE =====
