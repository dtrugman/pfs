#include "catch.hpp"
#include "test_utils.hpp"

#include "pfs/parser_error.hpp"
#include "pfs/parsers/pressure.hpp"
#include "pfs/procfs.hpp"

using namespace pfs::impl::parsers;

TEST_CASE("Parse pressure", "[procfs][pressure]")
{
    std::string line;
    std::string expected_type;
    pfs::pressure_record expected;

    SECTION("some")
    {
        line = "some avg10=1.53 avg60=0.12 avg300=0.08 total=1529452";

        expected_type   = "some";
        expected.avg10  = 1.53;
        expected.avg60  = 0.12;
        expected.avg300 = 0.08;
        expected.total  = 1529452;
    }

    SECTION("full")
    {
        line = "full avg10=0.00 avg60=0.00 avg300=0.00 total=0";

        expected_type   = "full";
        expected.avg10  = 0.0;
        expected.avg60  = 0.0;
        expected.avg300 = 0.0;
        expected.total  = 0;
    }

    auto out = parse_pressure_line(line);
    REQUIRE(out.first == expected_type);
    REQUIRE(out.second.avg10 == expected.avg10);
    REQUIRE(out.second.avg60 == expected.avg60);
    REQUIRE(out.second.avg300 == expected.avg300);
    REQUIRE(out.second.total == expected.total);
}

TEST_CASE("Parse corrupted pressure", "[procfs][pressure]")
{
    std::string line;

    SECTION("Missing token")
    {
        line = "some avg10=0.00 avg60=0.00 avg300=0.00";
    }

    SECTION("Unexpected key")
    {
        line = "some avg10=0.00 avg60=0.00 avg900=0.00 total=0";
    }

    SECTION("Invalid number")
    {
        line = "some avg10=x avg60=0.00 avg300=0.00 total=0";
    }

    REQUIRE_THROWS_AS(parse_pressure_line(line), pfs::parser_error);
}

TEST_CASE("Get pressure", "[procfs][pressure]")
{
    temp_dir test_dir{};
    test_dir.create_file("pressure/cpu",
                         "some avg10=2.00 avg60=1.00 avg300=0.50 total=100\n"
                         "full avg10=0.00 avg60=0.00 avg300=0.00 total=0\n");
    test_dir.create_file("pressure/irq",
                         "full avg10=0.10 avg60=0.20 avg300=0.30 total=42\n");
    test_dir.create_file("pressure/bad",
                         "half avg10=0.00 avg60=0.00 avg300=0.00 total=0\n");

    pfs::procfs fs{test_dir.get_root()};

    SECTION("some and full")
    {
        auto out = fs.get_pressure("cpu");
        REQUIRE(out.some.avg10 == 2.0);
        REQUIRE(out.some.avg60 == 1.0);
        REQUIRE(out.some.avg300 == 0.5);
        REQUIRE(out.some.total == 100);
        REQUIRE(out.full.avg10 == 0.0);
        REQUIRE(out.full.total == 0);
    }

    SECTION("full only")
    {
        auto out = fs.get_pressure("irq");
        REQUIRE(out.some.avg10 == 0.0);
        REQUIRE(out.some.total == 0);
        REQUIRE(out.full.avg10 == 0.1);
        REQUIRE(out.full.avg60 == 0.2);
        REQUIRE(out.full.avg300 == 0.3);
        REQUIRE(out.full.total == 42);
    }

    SECTION("Unexpected record type")
    {
        REQUIRE_THROWS_AS(fs.get_pressure("bad"), pfs::parser_error);
    }

    SECTION("Missing file")
    {
        REQUIRE_THROWS(fs.get_pressure("memory"));
    }
}
