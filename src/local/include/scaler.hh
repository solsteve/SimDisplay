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
 *  @file   scalse.hh
 *  @author Stephen W. Soliday
 *  @date   2026-Nov-15
 *
 *  Provides the interface for scaler for converting between world and device coordinates.
 */
// =======================================================================================


#ifndef __NMD_SCALER_HH
#define __NMD_SCALER_HH

#include <TLogger.hh>
#include <linalg/vec2.hh>


namespace nmd {


// =============================
struct RowCol {
  // ---------------------------
  int row = 0;
  int col = 0;
}; // end struct RowCol


// =======================================================================================
class Scaler {
  // -------------------------------------------------------------------------------------
 public:
  Scaler();


  ~Scaler();

  void        setWorld   (const real8_t llx, const real8_t lly,
                          const real8_t urx, const real8_t ury);

  void        setDevice  (const int height, const int width);

  void        set        (const real8_t llx, const real8_t lly,
                          const real8_t urx, const real8_t ury,
                          const int height, const int width);

  int         length     (const real8_t dx);
  RowCol      RC         (const vec2    pos);

  real8_t     getX1      () const { return state.x1; };
  real8_t     getY1      () const { return state.y1; };
  real8_t     getX2      () const { return state.x2; };
  real8_t     getY2      () const { return state.y2; };

  int         getNRows   () const { return state.nr; };
  int         getNCols   () const { return state.nc; };

  const vec2& getMin     () const { return min_pos; };
  const vec2& getMax     () const { return max_pos; };


 protected:

  class StateVars {
   public:
    int     nr, nc;
    real8_t x1, x2, y1, y2;

    StateVars() : nr{0}, nc{0}, x1{0.0}, x2{0.0}, y1{0.0}, y2{0.0} {};
    ~StateVars() {};

    void copy(const StateVars& that) {
      this->nr = that.nr;
      this->nc = that.nc;
      this->x1 = that.x1;
      this->y1 = that.y1;
      this->x2 = that.x2;
      this->y2 = that.y2;
     };

    bool notEqual(const StateVars& that) const {
      if (this->nr != that.nr) { return true; };
      if (this->nc != that.nc) { return true; };
      if (this->x1 <  that.x1) { return true; };
      if (this->y1 <  that.y1) { return true; };
      if (this->x2 <  that.x2) { return true; };
      if (this->y2 <  that.y2) { return true; };
      if (this->x1 >  that.x1) { return true; };
      if (this->y1 >  that.y1) { return true; };
      if (this->x2 >  that.x2) { return true; };
      if (this->y2 >  that.y2) { return true; };
      return false;
    }
  };

  int compile();

  real8_t cOff, cScl;
  real8_t rOff, rScl;
  StateVars state;
  StateVars lastState;

  vec2 min_pos, max_pos;

  TLOGGER_HEADER(logger);

}; // end class Scaler


}; // end namespace nmd


#endif


// =======================================================================================
// **                                    S C A L E R                                    **
// ======================================================================== END FILE =====
