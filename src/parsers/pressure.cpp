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

#include "pfs/parsers/pressure.hpp"
#include "pfs/parser_error.hpp"
#include "pfs/utils.hpp"

namespace pfs {
namespace impl {
namespace parsers {

namespace {

std::string parse_pressure_value(const std::string& token,
                                 const std::string& key,
                                 const std::string& line)
{
    static const char DELIM = '=';

    auto kv = utils::split_once(token, DELIM);
    if (kv.first != key)
    {
        throw parser_error("Corrupted pressure - Unexpected key", line);
    }
    return kv.second;
}

} // anonymous namespace

std::pair<std::string, pressure_record>
parse_pressure_line(const std::string& line)
{
    // Some examples:
    // clang-format off
    // some avg10=0.00 avg60=0.12 avg300=0.08 total=1529452
    // full avg10=0.00 avg60=0.00 avg300=0.00 total=0
    // clang-format on

    enum token
    {
        TYPE   = 0,
        AVG10  = 1,
        AVG60  = 2,
        AVG300 = 3,
        TOTAL  = 4,
        COUNT
    };

    auto tokens = utils::split(line);
    if (tokens.size() != COUNT)
    {
        throw parser_error("Corrupted pressure - Unexpected tokens count",
                           line);
    }

    try
    {
        pressure_record record;

        record.avg10 =
            std::stod(parse_pressure_value(tokens[AVG10], "avg10", line));
        record.avg60 =
            std::stod(parse_pressure_value(tokens[AVG60], "avg60", line));
        record.avg300 =
            std::stod(parse_pressure_value(tokens[AVG300], "avg300", line));
        utils::stot(parse_pressure_value(tokens[TOTAL], "total", line),
                    record.total);

        return std::make_pair(tokens[TYPE], record);
    }
    catch (const std::invalid_argument& ex)
    {
        throw parser_error("Corrupted pressure - Invalid argument", line);
    }
    catch (const std::out_of_range& ex)
    {
        throw parser_error("Corrupted pressure - Out of range", line);
    }
}

} // namespace parsers
} // namespace impl
} // namespace pfs
