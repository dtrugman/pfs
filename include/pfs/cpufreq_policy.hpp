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

#ifndef PFS_CPUFREQ_POLICY_HPP
#define PFS_CPUFREQ_POLICY_HPP

#include <set>
#include <string>

#include "types.hpp"

namespace pfs {

// Hint: See 'https://docs.kernel.org/admin-guide/pm/cpufreq.html'
class cpufreq_policy final
{
public:
    cpufreq_policy(const cpufreq_policy&) = default;
    cpufreq_policy(cpufreq_policy&&)      = default;

    cpufreq_policy& operator=(const cpufreq_policy&) = delete;
    cpufreq_policy& operator=(cpufreq_policy&&)      = delete;

    bool operator<(const cpufreq_policy& rhs) const;

public: // Properties
    const std::string& name() const;
    const std::string& dir() const;

public: // Getters
    std::set<int> get_affected_cpus() const;

    size_t get_cpuinfo_min_freq() const; // [unit: kHz]
    size_t get_cpuinfo_max_freq() const; // [unit: kHz]
    size_t get_scaling_cur_freq() const; // [unit: kHz]
    size_t get_scaling_min_freq() const; // [unit: kHz]
    size_t get_scaling_max_freq() const; // [unit: kHz]

    std::string get_scaling_governor() const;
    std::string get_scaling_driver() const;

private:
    friend class sysfs;
    cpufreq_policy(const std::string& sysfs_root, const std::string& name);

private:
    static std::string build_cpufreq_policy_root(const std::string& sysfs_root,
                                                 const std::string& name);

    size_t read_freq(const std::string& file) const;

private:
    static const std::string CPUFREQ_DIR;

private:
    const std::string _name;
    const std::string _cpufreq_policy_root;
};

} // namespace pfs

#endif // PFS_CPUFREQ_POLICY_HPP
