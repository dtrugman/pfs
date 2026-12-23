#include "catch.hpp"
#include "test_utils.hpp"

#include "pfs/sysfs.hpp"

TEST_CASE("Get cpufreq policies", "[sysfs][cpufreq]")
{
    static const std::string POLICY0("devices/system/cpu/cpufreq/policy0/");

    temp_dir test_dir{};
    test_dir.create_file(POLICY0 + "affected_cpus", "0 1 2 3\n");
    test_dir.create_file(POLICY0 + "cpuinfo_min_freq", "115200\n");
    test_dir.create_file(POLICY0 + "cpuinfo_max_freq", "2201600\n");
    test_dir.create_file(POLICY0 + "scaling_cur_freq", "1497600\n");
    test_dir.create_file(POLICY0 + "scaling_min_freq", "729600\n");
    test_dir.create_file(POLICY0 + "scaling_max_freq", "2201600\n");
    test_dir.create_file(POLICY0 + "scaling_governor", "schedutil\n");
    test_dir.create_file(POLICY0 + "scaling_driver", "cppc_cpufreq\n");
    test_dir.create_file("devices/system/cpu/cpufreq/policy4/affected_cpus",
                         "4\n");
    test_dir.create_file("devices/system/cpu/cpufreq/boost", "1\n");

    pfs::sysfs fs{test_dir.get_root()};

    SECTION("Enumerate")
    {
        auto policies = fs.get_cpufreq_policies();
        REQUIRE(policies.size() == 2);
        REQUIRE(policies.begin()->name() == "policy0");
        REQUIRE(policies.rbegin()->name() == "policy4");
    }

    SECTION("Policy")
    {
        auto policy = fs.get_cpufreq_policy("policy0");
        REQUIRE(policy.get_affected_cpus() == std::set<int>{0, 1, 2, 3});
        REQUIRE(policy.get_cpuinfo_min_freq() == 115200);
        REQUIRE(policy.get_cpuinfo_max_freq() == 2201600);
        REQUIRE(policy.get_scaling_cur_freq() == 1497600);
        REQUIRE(policy.get_scaling_min_freq() == 729600);
        REQUIRE(policy.get_scaling_max_freq() == 2201600);
        REQUIRE(policy.get_scaling_governor() == "schedutil");
        REQUIRE(policy.get_scaling_driver() == "cppc_cpufreq");
    }

    SECTION("Single CPU")
    {
        auto policy = fs.get_cpufreq_policy("policy4");
        REQUIRE(policy.get_affected_cpus() == std::set<int>{4});
    }

    SECTION("Missing file")
    {
        REQUIRE_THROWS(fs.get_cpufreq_policy("policy4").get_scaling_cur_freq());
    }
}
