// ====================================================================== BEGIN FILE =====
// **                           D R A W A B L E   C I R C L E                           **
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
/** @brief  Drawable Circle.
 *  @file   drawable_circle.cc
 *  @author Stephen W. Soliday
 *  @date   2026-Nov-08
 *
 *  Provides the methods for a drawable circle object.
 *  These objects are meant to be contained in a canvas display.
 */
// =======================================================================================


#include <drawable_circle.hh>


// =======================================================================================
nmd::DrawableCircle::DrawableCircle(const vec2& v, const real8_t r) :
    Drawable(v),
    radius{r}
{
  // -------------------------------------------------------------------------------------
}


// =======================================================================================
nmd::DrawableCircle::~DrawableCircle() {
  // -------------------------------------------------------------------------------------
}


// =======================================================================================
void  nmd::DrawableCircle::paint(wxAutoBufferedPaintDC& dc,
                        nmd::RGB_Pallet*       pallet,
                        nmd::Scaler*           scaler) {
  // -------------------------------------------------------------------------------------



  const int rad = scaler->length(radius);
  RowCol    rc  = scaler->RC(pos_xy);

  //std::cout << pos_xy.x << " " << pos_xy.y << " == " << rc.col << " " << rc.row << std::endl;

  //std::cout << radius << " == " << rad << std::endl;
  
    dc.SetPen(*wxBLACK_PEN);
    dc.SetBrush(*wxBLACK_BRUSH);

    dc.DrawCircle(rc.col, rc.row, rad);
}

// =======================================================================================
// **                           D R A W A B L E   C I R C L E                           **
// ======================================================================== END FILE =====
