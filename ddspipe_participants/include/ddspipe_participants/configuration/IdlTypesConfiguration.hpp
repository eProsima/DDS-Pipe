// Copyright 2026 Proyectos y Sistemas de Mantenimiento SL (eProsima).
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once

#include <set>
#include <string>
#include <vector>

namespace eprosima {
namespace ddspipe {
namespace participants {

/**
 * This data struct represents the configuration of the types loaded from IDL files
 */
struct IdlTypesConfiguration
{
    // IDL files whose types resolve the endpoints that do not share them
    std::set<std::string> paths {};
    // Directories where the includes of those IDL files are searched for, in order
    std::vector<std::string> include_paths {};
    // Whether the types loaded from IDL take priority over the ones shared by the endpoints
    bool priority {true};
};

} /* namespace participants */
} /* namespace ddspipe */
} /* namespace eprosima */
