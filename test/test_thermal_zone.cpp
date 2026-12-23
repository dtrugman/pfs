#include "catch.hpp"
#include "test_utils.hpp"

#include "pfs/sysfs.hpp"

TEST_CASE("Get thermal zones", "[sysfs][thermal_zone]")
{
    temp_dir test_dir{};
    test_dir.create_file("class/thermal/thermal_zone0/type", "cpu-thermal\n");
    test_dir.create_file("class/thermal/thermal_zone0/temp", "45250\n");
    test_dir.create_file("class/thermal/thermal_zone0/trip_point_0_type",
                         "passive\n");
    test_dir.create_file("class/thermal/thermal_zone0/trip_point_0_temp",
                         "99000\n");
    test_dir.create_file("class/thermal/thermal_zone0/trip_point_1_type",
                         "critical\n");
    test_dir.create_file("class/thermal/thermal_zone0/trip_point_1_temp",
                         "104500\n");
    test_dir.create_file("class/thermal/thermal_zone1/type", "ambient\n");
    test_dir.create_file("class/thermal/thermal_zone1/temp", "-5000\n");
    test_dir.create_file("class/thermal/cooling_device0/type", "pwm-fan\n");

    pfs::sysfs fs{test_dir.get_root()};

    SECTION("Enumerate")
    {
        auto zones = fs.get_thermal_zones();
        REQUIRE(zones.size() == 2);
        REQUIRE(zones.begin()->name() == "thermal_zone0");
        REQUIRE(zones.rbegin()->name() == "thermal_zone1");
    }

    SECTION("Zone with trip points")
    {
        auto zone = fs.get_thermal_zone("thermal_zone0");
        REQUIRE(zone.get_type() == "cpu-thermal");
        REQUIRE(zone.get_temp() == 45250);

        auto trip_points = zone.get_trip_points();
        REQUIRE(trip_points.size() == 2);
        REQUIRE(trip_points[0].type == "passive");
        REQUIRE(trip_points[0].temp == 99000);
        REQUIRE(trip_points[1].type == "critical");
        REQUIRE(trip_points[1].temp == 104500);
    }

    SECTION("Zone without trip points")
    {
        auto zone = fs.get_thermal_zone("thermal_zone1");
        REQUIRE(zone.get_type() == "ambient");
        REQUIRE(zone.get_temp() == -5000);
        REQUIRE(zone.get_trip_points().empty());
    }

    SECTION("Missing zone")
    {
        REQUIRE_THROWS(fs.get_thermal_zone("thermal_zone7").get_temp());
    }
}
