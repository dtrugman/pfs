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

#ifndef PFS_NET_INTERFACE_HPP
#define PFS_NET_INTERFACE_HPP

#include <string>

#include "types.hpp"

namespace pfs {

// Hint: See
// 'https://www.kernel.org/doc/Documentation/ABI/testing/sysfs-class-net'
class net_interface final
{
public:
    net_interface(const net_interface&) = default;
    net_interface(net_interface&&)      = default;

    net_interface& operator=(const net_interface&) = delete;
    net_interface& operator=(net_interface&&)      = delete;

    bool operator<(const net_interface& rhs) const;

public: // Properties
    const std::string& name() const;
    const std::string& dir() const;

public: // Getters
    // RFC 2863 state: up, down, lowerlayerdown, dormant, notpresent, testing
    // or unknown
    std::string get_operstate() const;

    // The kernel fails these reads (EINVAL) when the interface is
    // administratively down (carrier), or when its driver does not report
    // a speed and duplex (loopback, most wireless drivers)
    bool get_carrier() const;
    int get_speed() const;          // -1 when unknown [unit: Mb/s]
    std::string get_duplex() const; // full, half or unknown

    size_t get_mtu() const; // [unit: bytes]

private:
    friend class sysfs;
    net_interface(const std::string& sysfs_root, const std::string& name);

private:
    static std::string build_net_interface_root(const std::string& sysfs_root,
                                                const std::string& name);

private:
    static const std::string NET_DIR;

private:
    const std::string _name;
    const std::string _net_interface_root;
};

} // namespace pfs

#endif // PFS_NET_INTERFACE_HPP
