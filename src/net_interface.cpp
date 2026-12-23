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

#include "pfs/net_interface.hpp"
#include "pfs/parsers/number.hpp"
#include "pfs/utils.hpp"

namespace pfs {

using namespace impl;

const std::string net_interface::NET_DIR("class/net/");

net_interface::net_interface(const std::string& sysfs_root,
                             const std::string& name)
    : _name(name),
      _net_interface_root(build_net_interface_root(sysfs_root, name))
{}

std::string
net_interface::build_net_interface_root(const std::string& sysfs_root,
                                        const std::string& name)
{
    return sysfs_root + NET_DIR + name + '/';
}

bool net_interface::operator<(const net_interface& rhs) const
{
    return _name < rhs._name;
}

const std::string& net_interface::name() const
{
    return _name;
}

const std::string& net_interface::dir() const
{
    return _net_interface_root;
}

std::string net_interface::get_operstate() const
{
    static const std::string OPERSTATE_FILE("operstate");
    return utils::readline(_net_interface_root + OPERSTATE_FILE);
}

bool net_interface::get_carrier() const
{
    static const std::string CARRIER_FILE("carrier");
    auto path = _net_interface_root + CARRIER_FILE;

    int carrier;
    auto line = utils::readline(path);
    parsers::to_number(CARRIER_FILE, line, utils::base::decimal, carrier);
    return carrier != 0;
}

int net_interface::get_speed() const
{
    static const std::string SPEED_FILE("speed");
    auto path = _net_interface_root + SPEED_FILE;

    int speed;
    auto line = utils::readline(path);
    parsers::to_number(SPEED_FILE, line, utils::base::decimal, speed);
    return speed;
}

std::string net_interface::get_duplex() const
{
    static const std::string DUPLEX_FILE("duplex");
    return utils::readline(_net_interface_root + DUPLEX_FILE);
}

size_t net_interface::get_mtu() const
{
    static const std::string MTU_FILE("mtu");
    auto path = _net_interface_root + MTU_FILE;

    size_t mtu;
    auto line = utils::readline(path);
    parsers::to_number(MTU_FILE, line, utils::base::decimal, mtu);
    return mtu;
}

} // namespace pfs
