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
 *  @file   configuration.hh
 *  @author Stephen W. Soliday
 *  @date   2026-Nov-28
 *
 *  Provides the interface for a configuration map.
 */
// =======================================================================================


#ifndef __NMD_CONFIGURATION_HH
#define __NMD_CONFIGURATION_HH


#include <map>
#include <TLogger.hh>


namespace nmd {


// =======================================================================================
class Configuration {
  // -------------------------------------------------------------------------------------
 public:
  Configuration   ();
  ~Configuration  ();

  void*          getObject   (const std::string& key, int* status=nullptr);
  std::string    getString   (const std::string& key, int* status=nullptr);
  int            getInteger  (const std::string& key, int* status=nullptr);
  real8_t        getReal     (const std::string& key, int* status=nullptr);
  Configuration& getSub      (const std::string& key, int* status=nullptr);

  void           set         (const std::string& key, void* obj);
  void           set         (const std::string& key, const std::string& val);
  void           set         (const std::string& key, const int          val);
  void           set         (const std::string& key, const real8_t      val);

  void           addSub      (const std::string& key);

  static Configuration EmptyConfig;
  
 protected:
  std::map<std::string, void*>          object_map;
  std::map<std::string, std::string>    string_map;
  std::map<std::string, int>            integer_map;
  std::map<std::string, real8_t>        real_map;
  std::map<std::string, Configuration>  sub_map;

}; // end class Configuration


}; // end namespace nmd


#endif


// =======================================================================================
// **                         N M D   C O N F I G U R A T I O N                         **
// ======================================================================== END FILE =====
