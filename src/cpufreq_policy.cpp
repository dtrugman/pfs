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

#include "pfs/cpufreq_policy.hpp"
#include "pfs/parsers/number.hpp"
#include "pfs/utils.hpp"

namespace pfs {

using namespace impl;

const std::string cpufreq_policy::CPUFREQ_DIR("devices/system/cpu/cpufreq/");

cpufreq_policy::cpufreq_policy(const std::string& sysfs_root,
                               const std::string& name)
    : _name(name),
      _cpufreq_policy_root(build_cpufreq_policy_root(sysfs_root, name))
{}

std::string
cpufreq_policy::build_cpufreq_policy_root(const std::string& sysfs_root,
                                          const std::string& name)
{
    return sysfs_root + CPUFREQ_DIR + name + '/';
}

bool cpufreq_policy::operator<(const cpufreq_policy& rhs) const
{
    return _name < rhs._name;
}

const std::string& cpufreq_policy::name() const
{
    return _name;
}

const std::string& cpufreq_policy::dir() const
{
    return _cpufreq_policy_root;
}

std::set<int> cpufreq_policy::get_affected_cpus() const
{
    static const std::string AFFECTED_CPUS_FILE("affected_cpus");
    auto path = _cpufreq_policy_root + AFFECTED_CPUS_FILE;

    std::set<int> cpus;
    for (const auto& token : utils::split(utils::readline(path)))
    {
        int cpu;
        parsers::to_number(AFFECTED_CPUS_FILE, token, utils::base::decimal,
                           cpu);
        cpus.insert(cpu);
    }
    return cpus;
}

size_t cpufreq_policy::get_cpuinfo_min_freq() const
{
    return read_freq("cpuinfo_min_freq");
}

size_t cpufreq_policy::get_cpuinfo_max_freq() const
{
    return read_freq("cpuinfo_max_freq");
}

size_t cpufreq_policy::get_scaling_cur_freq() const
{
    return read_freq("scaling_cur_freq");
}

size_t cpufreq_policy::get_scaling_min_freq() const
{
    return read_freq("scaling_min_freq");
}

size_t cpufreq_policy::get_scaling_max_freq() const
{
    return read_freq("scaling_max_freq");
}

std::string cpufreq_policy::get_scaling_governor() const
{
    static const std::string SCALING_GOVERNOR_FILE("scaling_governor");
    return utils::readline(_cpufreq_policy_root + SCALING_GOVERNOR_FILE);
}

std::string cpufreq_policy::get_scaling_driver() const
{
    static const std::string SCALING_DRIVER_FILE("scaling_driver");
    return utils::readline(_cpufreq_policy_root + SCALING_DRIVER_FILE);
}

size_t cpufreq_policy::read_freq(const std::string& file) const
{
    auto path = _cpufreq_policy_root + file;

    size_t freq;
    auto line = utils::readline(path);
    parsers::to_number(file, line, utils::base::decimal, freq);
    return freq;
}

} // namespace pfs
