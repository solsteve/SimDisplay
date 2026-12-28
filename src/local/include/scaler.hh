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

  real8_t     getX1      () const { return x1; };
  real8_t     getY1      () const { return y1; };
  real8_t     getX2      () const { return x2; };
  real8_t     getY2      () const { return y2; };

  int         getNRows   () const { return nr; };
  int         getNCols   () const { return nc; };

  const vec2& getMin     () const { return min_pos; };
  const vec2& getMax     () const { return max_pos; };


 protected:

  int compile();

  real8_t cOff, cScl;
  real8_t rOff, rScl;
  real8_t x1, x2, y1, y2;
  int     nr, nc;

  vec2 min_pos, max_pos;

  TLOGGER_HEADER(logger);

}; // end class Scaler


}; // end namespace nmd


#endif


// =======================================================================================
// **                                    S C A L E R                                    **
// ======================================================================== END FILE =====
