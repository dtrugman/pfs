#include "catch.hpp"
#include "test_utils.hpp"

#include "pfs/sysfs.hpp"

TEST_CASE("Get network interfaces", "[sysfs][net_interface]")
{
    temp_dir test_dir{};
    test_dir.create_file("class/net/eth0/operstate", "up\n");
    test_dir.create_file("class/net/eth0/carrier", "1\n");
    test_dir.create_file("class/net/eth0/speed", "1000\n");
    test_dir.create_file("class/net/eth0/duplex", "full\n");
    test_dir.create_file("class/net/eth0/mtu", "1500\n");
    test_dir.create_file("class/net/eth1/operstate", "down\n");
    test_dir.create_file("class/net/eth1/carrier", "0\n");
    test_dir.create_file("class/net/eth1/speed", "-1\n");
    test_dir.create_file("class/net/eth1/duplex", "unknown\n");
    test_dir.create_file("class/net/lo/operstate", "unknown\n");
    test_dir.create_file("class/net/lo/mtu", "65536\n");

    pfs::sysfs fs{test_dir.get_root()};

    SECTION("Enumerate")
    {
        auto interfaces = fs.get_net_interfaces();
        REQUIRE(interfaces.size() == 3);
        REQUIRE(interfaces.begin()->name() == "eth0");
        REQUIRE(interfaces.rbegin()->name() == "lo");
    }

    SECTION("Link up")
    {
        auto interface = fs.get_net_interface("eth0");
        REQUIRE(interface.get_operstate() == "up");
        REQUIRE(interface.get_carrier());
        REQUIRE(interface.get_speed() == 1000);
        REQUIRE(interface.get_duplex() == "full");
        REQUIRE(interface.get_mtu() == 1500);
    }

    SECTION("Link down")
    {
        auto interface = fs.get_net_interface("eth1");
        REQUIRE(interface.get_operstate() == "down");
        REQUIRE_FALSE(interface.get_carrier());
        REQUIRE(interface.get_speed() == -1);
        REQUIRE(interface.get_duplex() == "unknown");
    }

    SECTION("No speed")
    {
        auto interface = fs.get_net_interface("lo");
        REQUIRE(interface.get_mtu() == 65536);
        REQUIRE_THROWS(interface.get_speed());
    }
}
