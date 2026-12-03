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

/**
 * @file idl_types.hpp
 */

#pragma once

#include <map>
#include <string>
#include <vector>

#include <fastdds/dds/xtypes/dynamic_types/DynamicType.hpp>
#include <fastdds/dds/xtypes/type_representation/detail/dds_xtypes_typeobject.hpp>

#include <cpp_utils/ReturnCode.hpp>

#include <ddspipe_participants/library/library_dll.h>

namespace eprosima {
namespace ddspipe {
namespace participants {

/**
 * @brief Load the structures declared in IDL files.
 *
 * The types are not registered anywhere, so it is up to the caller to decide what to do with them.
 * Loading is best effort: an IDL file that cannot be loaded is logged and the others are still loaded. A type name
 * already present in \c types keeps its first definition, and a different definition of it is left out.
 *
 * @param idl_paths IDL files to load the types from.
 * @param include_paths Directories searched for the files included by the IDL files.
 * @param types Vector where the loaded types are appended.
 * @return \c RETCODE_OK if everything was loaded, \c RETCODE_ERROR if something was left out, and
 * \c RETCODE_NO_DATA if no types were found. Parsing errors inside a file are not always reported in the return
 * code, but they are logged.
 */
DDSPIPE_PARTICIPANTS_DllAPI
utils::ReturnCode load_idl_types(
        const std::vector<std::string>& idl_paths,
        const std::vector<std::string>& include_paths,
        std::vector<fastdds::dds::DynamicType::_ref_type>& types);

/**
 * @brief Choose between the type identifier shared by an endpoint and the one loaded from IDL for its type.
 *
 * The types loaded from IDL are matched by name, and are chosen either by priority or because the endpoint did not
 * share its complete type.
 *
 * @param type_name Name of the type of the endpoint.
 * @param type_identifier Complete type identifier shared by the endpoint.
 * @param idl_types Complete type identifiers of the types loaded from IDL, by type name.
 * @param idl_types_priority Whether the types loaded from IDL take priority over the ones shared by the endpoints.
 * @return The type identifier to use for the type of the endpoint.
 */
DDSPIPE_PARTICIPANTS_DllAPI
fastdds::dds::xtypes::TypeIdentifier resolve_type_identifier(
        const std::string& type_name,
        const fastdds::dds::xtypes::TypeIdentifier& type_identifier,
        const std::map<std::string, fastdds::dds::xtypes::TypeIdentifier>& idl_types,
        bool idl_types_priority);

} /* namespace participants */
} /* namespace ddspipe */
} /* namespace eprosima */
