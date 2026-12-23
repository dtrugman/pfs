/*
 *  Copyright 2020-present Daniel Trugman
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef PFS_THERMAL_ZONE_HPP
#define PFS_THERMAL_ZONE_HPP

#include <string>
#include <vector>

#include "types.hpp"

namespace pfs {

// Hint: See 'https://docs.kernel.org/driver-api/thermal/sysfs-api.html'
class thermal_zone final
{
public:
    thermal_zone(const thermal_zone&) = default;
    thermal_zone(thermal_zone&&)      = default;

    thermal_zone& operator=(const thermal_zone&) = delete;
    thermal_zone& operator=(thermal_zone&&)      = delete;

    bool operator<(const thermal_zone& rhs) const;

public: // Properties
    const std::string& name() const;
    const std::string& dir() const;

public: // Getters
    std::string get_type() const;
    long long get_temp() const; // [unit: millidegree Celsius]
    std::vector<thermal_trip_point> get_trip_points() const;

private:
    friend class sysfs;
    thermal_zone(const std::string& sysfs_root, const std::string& name);

private:
    static std::string build_thermal_zone_root(const std::string& sysfs_root,
                                               const std::string& name);

private:
    static const std::string THERMAL_DIR;

private:
    const std::string _name;
    const std::string _thermal_zone_root;
};

} // namespace pfs

#endif // PFS_THERMAL_ZONE_HPP
