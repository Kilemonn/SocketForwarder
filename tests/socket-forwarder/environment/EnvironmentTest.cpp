#include <gtest/gtest.h>
#include "../../../socket-forwarder/environment/Environment.h"
#include "TempEnvironment.hpp"

#include <optional>

namespace forwarder
{
    TEST(EnvironmentTest, split_withElements)
    {
        std::string input = "some-text-that-is-separated...";
        std::string delimiter = "-";

        std::vector<std::string> strings = split(input, delimiter);
        std::vector<std::string> expected = {"some", "text", "that", "is", "separated..."};

        ASSERT_EQ(expected.size(), strings.size());
        for (int i = 0; i < expected.size(); i++)
        {
            ASSERT_EQ(expected[i], strings[i]);
        }
    }

    TEST(EnvironmentTest, split_emptyInput)
    {
        std::string input = "";
        std::string delimiter = "-";

        std::vector<std::string> strings = forwarder::split(input, delimiter);
        std::vector<std::string> expected = { "" };

        ASSERT_EQ(expected.size(), strings.size());
        for (int i = 0; i < expected.size(); i++)
        {
            ASSERT_EQ(expected[i], strings[i]);
        }
    }

    TEST(EnvironmentTest, split_delimiterDoesNotExist)
    {
        std::string input = "some-text-that-is-separated...";
        std::string delimiter = "!";

        std::vector<std::string> strings = split(input, delimiter);
        std::vector<std::string> expected = { "some-text-that-is-separated..." };

        ASSERT_EQ(expected.size(), strings.size());
        for (int i = 0; i < expected.size(); i++)
        {
            ASSERT_EQ(expected[i], strings[i]);
        }
    }

    TEST(EnvironmentTest, getVariablesWithPrefix)
    {
        std::string prefix = TCP_GROUP_PREFIX;
        std::string property1 = prefix + "my-group.sender.port";
        std::string property1AndValue = property1 + "=12345";

        char* envp[] = { property1AndValue.data(), "banana=value", "cherry", nullptr };
        std::vector<std::pair<std::string, std::string>> variables = getVariablesWithPrefix(prefix, envp);

        ASSERT_EQ(1, variables.size());
        auto [key, value] = variables.at(0);
        ASSERT_EQ(property1, key);
        ASSERT_EQ("12345", value);
    }

    TEST(EnvironmentTest, getGroupsWithPrefix)
    {
        std::string prefix = TCP_GROUP_PREFIX;
        std::string group1Property1 = prefix + "group1.property1";
        std::string group1Property1WithValue = group1Property1 + "=99999";

        std::string group1Property2 = prefix + "group1.property2";
        std::string group1Property2WithValue = group1Property2 + "=11111";

        std::string group2Property1 = prefix + "group2.property1";
        std::string group2Property1WithValue = group2Property1 + "=22222";

        std::string group3Property1 = prefix + "group3.property1";
        std::string group3Property1WithValue = group3Property1 + "=33333";

        char* envp[] = { group1Property1WithValue.data(), group1Property2WithValue.data(), group2Property1WithValue.data(), 
            group3Property1WithValue.data(), "without-prefix=55555", nullptr };

        
        std::vector<std::pair<std::string, std::string>> variables = getVariablesWithPrefix(prefix, envp);
        std::set<std::string> groups = getGroupsWithPrefix(prefix, variables);

        ASSERT_EQ(3, groups.size());
        ASSERT_NE(groups.find("group1"), groups.end());
        ASSERT_NE(groups.find("group2"), groups.end());
        ASSERT_NE(groups.find("group3"), groups.end());
    }

    TEST(EnvironmentTest, getHostIPVersion)
    {
        std::optional<std::string> opt = forwarder::getEnvironmentVariableValue(forwarder::HOST_IP_VERSION);
        ASSERT_FALSE(opt.has_value());

        ASSERT_EQ(kt::InternetProtocolVersion::Any, forwarder::getHostIPVersion());

        {
            TemporaryEnvironment env({
                {forwarder::HOST_IP_VERSION, "invalid-version"}
            });
            ASSERT_EQ(kt::InternetProtocolVersion::Any, forwarder::getHostIPVersion());
        }

        {
            TemporaryEnvironment env({
                {forwarder::HOST_IP_VERSION, "ipv4"}
            });
            ASSERT_EQ(kt::InternetProtocolVersion::IPV4, forwarder::getHostIPVersion());
        }
        {
            TemporaryEnvironment env({
                {forwarder::HOST_IP_VERSION, "IpV4"}
            });
            ASSERT_EQ(kt::InternetProtocolVersion::IPV4, forwarder::getHostIPVersion());
        }

        {
            TemporaryEnvironment env({
                {forwarder::HOST_IP_VERSION, "ipv6"}
            });
            ASSERT_EQ(kt::InternetProtocolVersion::IPV6, forwarder::getHostIPVersion());
        }
        {
            TemporaryEnvironment env({
                {forwarder::HOST_IP_VERSION, "iPv6"}
            });
            ASSERT_EQ(kt::InternetProtocolVersion::IPV6, forwarder::getHostIPVersion());
        }
    }

    TEST(EnvironmentTest, getEnvironmentVariableValueOrDefault)
    {
        std::string property = "test-property";
        std::string defaultValue = "default";
        std::optional<std::string> opt = forwarder::getEnvironmentVariableValue(property);
        ASSERT_FALSE(opt.has_value());

        std::string result = forwarder::getEnvironmentVariableValueOrDefault(property, defaultValue);
        ASSERT_EQ(defaultValue, result);

        {
            std::string value = "value";
            TemporaryEnvironment env({
                {property, value}
            });

            opt = forwarder::getEnvironmentVariableValue(property);
            ASSERT_TRUE(opt.has_value());

            result = forwarder::getEnvironmentVariableValueOrDefault(property, defaultValue);
            ASSERT_NE(defaultValue, result);
            ASSERT_EQ(value, result);
        }
    }

}
