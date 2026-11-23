// ====================================================================== BEGIN FILE =====
// **                                T R Y   T H I N G S                                **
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
/** @brief  
 *  @file   TryThings.cc
 *  @author Stephen W. Soliday
 *  @date   202y-Mmm-dd
 *
 *  Provides the interface an methods for experimantation.
 */
// =======================================================================================

#include <trncmp.hh>
#include <TLogger.hh>
#include <Dice.hh>

#include <linalg/vec2.hh>
#include <scaler.hh>


void AssertVec(const std::string& label, const real8_t e, const real8_t g) {
  std::cerr << label << "\tExpected: " << e << "\tGot: " << g;
  if (e < g) {
    std::cerr << "\t< FAIL: " << (e-g) << "\n";
  } else {
    if (e > g) {
    std::cerr << "\t> FAIL: " << (e-g) << "\n";
    } else {
    std::cerr << "\t  PASS\n";
    }
  }
}


void AssertVec(const std::string& label, const int e, const int g) {
  std::cerr << label << "\tExpected: " << e << "\tGot: " << g;
  if (e < g) {
    std::cerr << "\t< FAIL: " << (e-g) << "\n";
  } else {
    if (e > g) {
    std::cerr << "\t> FAIL: " << (e-g) << "\n";
    } else {
    std::cerr << "\t  PASS\n";
    }
  }
}


struct TestSet {
  real8_t x = 0.0e0;
  real8_t y = 0.0e0;
  int     c = 1;
  int     r = 1;
};


// =======================================================================================
void TEST01(void) {
  // -------------------------------------------------------------------------------------
  Dice& dd = Dice::getInstance();
  dd.seed_set();

  // ----- parameters --------------------------------------------------------------------

  constexpr int N = 3;
  constexpr real8_t x1[N] = {-20.0, -40.0,  30.0};
  constexpr real8_t y1[N] = { 30.0,  10.0, -60.0};

  constexpr real8_t x2[N] = {180.0, 110.0, 130.0};
  constexpr real8_t y2[N] = {150.0, 100.0,   0.0};

  constexpr int     nr[N] = { 70,    30,    30};
  constexpr int     nc[N] = { 50,    50,    70};

  // ----- test vectors ------------------------------------------------------------------

  std::vector<TestSet> T[N] = {
    {{ -20.0,  150.0,   0, 20 },
     { -20.0,   30.0,   0, 50 },
     { 180.0,  150.0,  50, 20 },
     { 180.0,   30.0,  50, 50 },
     { -20.0,  230.0,   0,  0 },
     { -20.0,  -50.0,   0, 70 },
     { 180.0,  230.0,  50,  0 },
     { 180.0,  -50.0,  50, 70 }},

    {{ -40.0,  100.0,   0,  0 },
     { -40.0,   10.0,   0, 30 },
     { 110.0,  100.0,  50,  0 },
     { 110.0,   10.0,  50, 30 }},

    {{  30.0,    0.0,  10,  0 },
     {  30.0,  -60.0,  10, 30 },
     { 130.0,    0.0,  60,  0 },
     { 130.0,  -60.0,  60, 30 },
     {  10.0,    0.0,   0,  0 },
     {  10.0,  -60.0,   0, 30 },
     { 150.0,    0.0,  70,  0 },
     { 150.0,  -60.0,  70, 30 }}
  };

  // -------------------------------------------------------------------------------------

  nmd::Scaler S;

  for (int i=0; i<N; i++) {
    S.set(x1[i], y1[i], x2[i], y2[i], nr[i], nc[i]);

    for (auto tv : T[i]) {
      std::cerr << "\n" << tv.x << "\t" << tv.y << "\n";

      nmd::RowCol rs = S.RC({tv.x, tv.y});

      AssertVec("Row", tv.r, rs.row);
      AssertVec("Col", tv.c, rs.col);
    }
  }

}


// =======================================================================================
void TEST02(void) {
  // -------------------------------------------------------------------------------------
  Dice& dd = Dice::getInstance();
  dd.seed_set();

  // ----- parameters --------------------------------------------------------------------

  constexpr int N = 3;

  constexpr real8_t x1[N] = {-30.0,   20.0,  -10.0};
  constexpr real8_t y1[N] = {  0.0, -170.0, -140.0};

  constexpr real8_t x2[N] = { 90.0,  220.0,  150.0};
  constexpr real8_t y2[N] = {120.0,   30.0,   20.0};

  constexpr int     nr[N] = { 60,     40,     40};
  constexpr int     nc[N] = { 40,     40,     80};

  // ----- test vectors ------------------------------------------------------------------

  std::vector<TestSet> T[N] = {
    {{ -30.0,  120.0,   0, 10 },
     { -30.0,    0.0,   0, 50 },
     {  90.0,  120.0,  40, 10 },
     {  90.0,    0.0,  40, 50 },
     { -30.0,  150.0,   0,  0 },
     { -30.0,  -30.0,   0, 60 },
     {  90.0,  150.0,  40,  0 },
     {  90.0,  -30.0,  40, 60 }},

    {{  20.0,   30.0,   0,  0 },
     {  20.0, -170.0,   0, 40 },
     { 220.0,   30.0,  40,  0 },
     { 220.0, -170.0,  40, 40 }},

    {{ -10.0,   20.0,  20,  0 },
     { -10.0, -140.0,  20, 40 },
     { 150.0,   20.0,  60,  0 },
     { 150.0, -140.0,  60, 40 },
     { -90.0,   20.0,   0,  0 },
     { -90.0, -140.0,   0, 40 },
     { 230.0,   20.0,  80,  0 },
     { 230.0, -140.0,  80, 40 }}
  };

  // -------------------------------------------------------------------------------------

  nmd::Scaler S;

  for (int i=0; i<N; i++) {
    S.set(x1[i], y1[i], x2[i], y2[i], nr[i], nc[i]);

    for (auto tv : T[i]) {
      std::cerr << "\n" << tv.x << "\t" << tv.y << "\n";

      nmd::RowCol rs = S.RC({tv.x, tv.y});

      AssertVec("Row", tv.r, rs.row);
      AssertVec("Col", tv.c, rs.col);
    }
  }

}


// =======================================================================================
void TEST03(void) {
  // -------------------------------------------------------------------------------------
  Dice& dd = Dice::getInstance();
  dd.seed_set();

  // ----- parameters --------------------------------------------------------------------

  constexpr int N = 3;

  constexpr real8_t x1[N] = {  30.0,  40.0,  70.0};
  constexpr real8_t y1[N] = {-260.0,  30.0, -50.0};

  constexpr real8_t x2[N] = { 130.0,  80.0, 130.0};
  constexpr real8_t y2[N] = {-110.0,  90.0,  40.0};

  constexpr int     nr[N] = {  70,    30,    30};
  constexpr int     nc[N] = {  20,    20,    80};

  // ----- test vectors ------------------------------------------------------------------

  std::vector<TestSet> T[N] = {
    {{  30.0, -110.0,   0, 20 },
     {  30.0, -260.0,   0, 50 },
     { 130.0, -110.0,  20, 20 },
     { 130.0, -260.0,  20, 50 },
     {  30.0,  -10.0,   0,  0 },
     {  30.0, -360.0,   0, 70 },
     { 130.0,  -10.0,  20,  0 },
     { 130.0, -360.0,  20, 70 }},

    {{  40.0,   90.0,   0,  0 },
     {  40.0,   30.0,   0, 30 },
     {  80.0,   90.0,  20,  0 },
     {  80.0,   30.0,  20, 30 }},

    {{  70.0,   40.0,  30,  0 },
     {  70.0,  -50.0,  30, 30 },
     { 130.0,   40.0,  50,  0 },
     { 130.0,  -50.0,  50, 30 },
     { -20.0,   40.0,   0,  0 },
     { -20.0,  -50.0,   0, 30 },
     { 220.0,   40.0,  80,  0 },
     { 220.0,  -50.0,  80, 30 }}
  };

  // -------------------------------------------------------------------------------------

  nmd::Scaler S;

  for (int i=0; i<N; i++) {
    S.set(x1[i], y1[i], x2[i], y2[i], nr[i], nc[i]);

    for (auto tv : T[i]) {
      std::cerr << "\n" << tv.x << "\t" << tv.y << "\n";

      nmd::RowCol rs = S.RC({tv.x, tv.y});

      AssertVec("Row", tv.r, rs.row);
      AssertVec("Col", tv.c, rs.col);
    }
  }

}


// =======================================================================================
int main( void ) {
  // -------------------------------------------------------------------------------------

  TLogger::getInstance().setConsoleLevel( TLogger::DEBUG );

  TEST01();
  TEST02();
  TEST03();

  return 0;
}


// =======================================================================================
// **                                T R Y   T H I N G S                                **
// ======================================================================== END FILE =====
