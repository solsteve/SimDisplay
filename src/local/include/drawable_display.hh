// ====================================================================== BEGIN FILE =====
// **                          D R A W A B L E   D I S P L A Y                          **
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
/** @brief  Drawable Display
 *  @file   drawable_display.hh
 *  @author Stephen W. Soliday
 *  @date   2026-Nov-13
 *
 *  Provides the interface for a drawable container / display panel.
 */
// =======================================================================================


#ifndef __DRAWABLE_DISPLAY_HH
#define __DRAWABLE_DISPLAY_HH


#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <wx/image.h>
#include <wx/bitmap.h>

#include <display_panel.hh>
#include <drawable.hh>


namespace nmd {


// =======================================================================================
class DrawableDisplay : public DisplayPanel {
  // -------------------------------------------------------------------------------------
 public:

  explicit DrawableDisplay   (wxWindow* parent,
                              RGB_Pallet* r,
                              Scaler* s);

  virtual void updateDisplay ();
  virtual void OnPaint       (wxPaintEvent& event);

  void add(Drawable* obj);

 protected:

  std::vector<Drawable*>  objects;    //< container of drawable objects
  RGB_Pallet* pallet;
  Scaler* scaler;

  EMPTY_PROTOTYPE(DrawableDisplay);

}; // end class DrawableDisplay


}; // end namespace nmd


#endif


// =======================================================================================
// **                              G R I D   D I S P L A Y                              **
// ======================================================================== END FILE =====
