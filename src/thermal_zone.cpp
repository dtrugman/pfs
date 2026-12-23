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

#include <string>

#include "pfs/parsers/number.hpp"
#include "pfs/thermal_zone.hpp"
#include "pfs/utils.hpp"

namespace pfs {

using namespace impl;

const std::string thermal_zone::THERMAL_DIR("class/thermal/");

thermal_zone::thermal_zone(const std::string& sysfs_root,
                           const std::string& name)
    : _name(name), _thermal_zone_root(build_thermal_zone_root(sysfs_root, name))
{}

std::string thermal_zone::build_thermal_zone_root(const std::string& sysfs_root,
                                                  const std::string& name)
{
    return sysfs_root + THERMAL_DIR + name + '/';
}

bool thermal_zone::operator<(const thermal_zone& rhs) const
{
    return _name < rhs._name;
}

const std::string& thermal_zone::name() const
{
    return _name;
}

const std::string& thermal_zone::dir() const
{
    return _thermal_zone_root;
}

std::string thermal_zone::get_type() const
{
    static const std::string TYPE_FILE("type");
    auto path = _thermal_zone_root + TYPE_FILE;

    return utils::readline(path);
}

long long thermal_zone::get_temp() const
{
    static const std::string TEMP_FILE("temp");
    auto path = _thermal_zone_root + TEMP_FILE;

    long long temp;
    auto line = utils::readline(path);
    parsers::to_number(TEMP_FILE, line, utils::base::decimal, temp);
    return temp;
}

std::vector<thermal_trip_point> thermal_zone::get_trip_points() const
{
    static const std::string TRIP_PREFIX("trip_point_");
    static const std::string TYPE_SUFFIX("_type");
    static const std::string TEMP_SUFFIX("_temp");

    size_t count = 0;
    for (const auto& file : utils::enumerate_files(_thermal_zone_root))
    {
        if (file.compare(0, TRIP_PREFIX.size(), TRIP_PREFIX) == 0 &&
            file.size() > TYPE_SUFFIX.size() &&
            file.compare(file.size() - TYPE_SUFFIX.size(), TYPE_SUFFIX.size(),
                         TYPE_SUFFIX) == 0)
        {
            ++count;
        }
    }

    std::vector<thermal_trip_point> trip_points;
    for (size_t i = 0; i < count; ++i)
    {
        auto trip_root = _thermal_zone_root + TRIP_PREFIX + std::to_string(i);

        thermal_trip_point trip_point;
        trip_point.type = utils::readline(trip_root + TYPE_SUFFIX);

        auto line = utils::readline(trip_root + TEMP_SUFFIX);
        parsers::to_number(TRIP_PREFIX + std::to_string(i) + TEMP_SUFFIX, line,
                           utils::base::decimal, trip_point.temp);

        trip_points.push_back(trip_point);
    }

    return trip_points;
}

} // namespace pfs
