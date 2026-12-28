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
 *  @file   object_demo.hh
 *  @author Stephen W. Soliday
 *  @date   2026-Nov-27
 *
 *  Provides the interface for a grid display based simulation.
 */
// =======================================================================================


#ifndef __NMD_OBJECTDEMO_HH
#define __NMD_OBJECTDEMO_HH


#include <simulation.hh>
#include <scaler.hh>
#include <rgb_pallet.hh>
#include <drawable_circle.hh>


namespace nmd {

// =======================================================================================
class Ball : public DrawableCircle {
 // -------------------------------------------------------------------------------------
 public:
  Ball                 (const vec2& v, const real8_t r);
  virtual     ~Ball    ();
  void         setVel  (const vec2& v);
  vec2&        getVel  ();

  void         update  (const real8_t dt, const vec2& mn, const vec2& mx);

  std::string  debug   ();

 protected:
  vec2 vel_xy;  // real world coordinate velocity of the drawable's reference point.

};

 

// =======================================================================================
class ObjectDemo : public Simulation {
  // -------------------------------------------------------------------------------------
 public:
  ObjectDemo          ();
  virtual ~ObjectDemo ();

  virtual int           getMoreNumberOfButtons () const;
  virtual wxAnyButton*  getMoreButtons         (wxPanel* parent, const int n);
  virtual DisplayPanel* getDisplayPanel        (wxPanel* parent);

  virtual void          runProcess             ();


 protected:

  int32_t            delay;    //< simulation time step in milliseconds.
  Scaler*            scaler;   //< world coordinate scaler.
  RGB_Pallet*        pallet;   //< color pallet.

  Ball*   ball;

  void seed();

  virtual void onInit ();

  EMPTY_PROTOTYPE(ObjectDemo);

}; // end class ObjectDemo


}; // end namespace nmd


#endif


// =======================================================================================
// **                               O B J E C T   D E M O                               **
// ======================================================================== END FILE =====
