// ====================================================================== BEGIN FILE =====
// **                         N M D   C O N F I G U R A T I O N                         **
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
/** @brief  Configuration Map.
 *  @file   configuration.cc
 *  @author Stephen W. Soliday
 *  @date   2026-Nov-28
 *
 *  Provides the methods for a configuration.
 */
// =======================================================================================


#include <configuration.hh>

nmd::Configuration nmd::Configuration::EmptyConfig;

// =======================================================================================
// ---------------------------------------------------------------------------------------
nmd::Configuration::Configuration() :
    object_map(),
    string_map(),
    integer_map(),
    real_map(),
    sub_map()
{
  // -------------------------------------------------------------------------------------

}


// =======================================================================================
// ---------------------------------------------------------------------------------------
nmd::Configuration::~Configuration() {
  // -------------------------------------------------------------------------------------
  //objectr_map.clear();
  //string_map.clear();
  integer_map.clear();
  real_map.clear();
  sub_map.clear();
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
void* nmd::Configuration::getObject(const std::string& key, int* status) {
  // -------------------------------------------------------------------------------------
  if (static_cast<int*>(0) != status) {
    *status = 0;
  }
  try {
    return object_map.at(key);
  } catch( const std::out_of_range& oor) {
  }
  if (static_cast<int*>(0) != status) {
    *status = 1;
  }
  return nullptr;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
std::string nmd::Configuration::getString(const std::string& key, int* status) {
  // -------------------------------------------------------------------------------------
  if (static_cast<int*>(0) != status) {
    *status = 0;
  }
  try {
    return string_map.at(key);
  } catch( const std::out_of_range& oor) {
  }
  if (static_cast<int*>(0) != status) {
    *status = 1;
  }
  return std::string("");
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
int nmd::Configuration::getInteger(const std::string& key, int* status) {
  // -------------------------------------------------------------------------------------
  if (static_cast<int*>(0) != status) {
    *status = 0;
  }
  try {
    return integer_map.at(key);
  } catch( const std::out_of_range& oor) {
  }
  if (static_cast<int*>(0) != status) {
    *status = 1;
  }
  return 0;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
real8_t nmd::Configuration::getReal(const std::string& key, int* status) {
  // -------------------------------------------------------------------------------------
  if (static_cast<int*>(0) != status) {
    *status = 0;
  }
  try {
    return real_map.at(key);
  } catch( const std::out_of_range& oor) {
  }
  if (static_cast<int*>(0) != status) {
    *status = 1;
  }
  return 0.0E0;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
nmd::Configuration& nmd::Configuration::getSub(const std::string& key, int* status) {
  // -------------------------------------------------------------------------------------
  if (static_cast<int*>(0) != status) {
    *status = 0;
  }
  try {
    return sub_map.at(key);
  } catch( const std::out_of_range& oor) {
  }
  if (static_cast<int*>(0) != status) {
    *status = 1;
  }
  return nmd::Configuration::EmptyConfig;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
void nmd::Configuration::set(const std::string& key, void* obj) {
  // -------------------------------------------------------------------------------------
  object_map[key] = obj;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
void nmd::Configuration::set(const std::string& key, const std::string& val) {
  // -------------------------------------------------------------------------------------
  string_map[key] = val;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
void nmd::Configuration::set(const std::string& key, const int val) {
  // -------------------------------------------------------------------------------------
  integer_map[key] = val;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
void nmd::Configuration::set(const std::string& key, const real8_t val) {
  // -------------------------------------------------------------------------------------
  real_map[key] = val;
}


// =======================================================================================
// ---------------------------------------------------------------------------------------
void nmd::Configuration::addSub(const std::string& key) {
  // -------------------------------------------------------------------------------------
  sub_map.emplace(key, nmd::Configuration());
}


// =======================================================================================
// **                         N M D   C O N F I G U R A T I O N                         **
// ======================================================================== END FILE =====
