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
 * @file idl_types.cpp
 */

#include <algorithm>

#include <fastdds/dds/xtypes/dynamic_types/DynamicTypeBuilder.hpp>
#include <fastdds/dds/xtypes/dynamic_types/DynamicTypeBuilderFactory.hpp>

#include <cpp_utils/Log.hpp>

#include <ddspipe_participants/utils/idl_types.hpp>

namespace eprosima {
namespace ddspipe {
namespace participants {

utils::ReturnCode load_idl_types(
        const std::vector<std::string>& idl_paths,
        const std::vector<std::string>& include_paths,
        std::vector<fastdds::dds::DynamicType::_ref_type>& types)
{
    const auto previous_size = types.size();
    bool failed = false;

    for (const auto& idl_path : idl_paths)
    {
        const auto ret = fastdds::dds::DynamicTypeBuilderFactory::get_instance()->for_each_type_w_uri(
            idl_path,
            include_paths,
            [&](fastdds::dds::DynamicTypeBuilder::_ref_type builder)
            {
                // Only structures can be the type of a topic
                if (builder->get_kind() != fastdds::dds::TK_STRUCTURE)
                {
                    return true;
                }

                const auto dynamic_type = builder->build();

                if (!dynamic_type)
                {
                    EPROSIMA_LOG_WARNING(DDSPIPE_IDL_TYPES,
                    "Failed to build type " << builder->get_name() << " from IDL path " << idl_path << ".");
                    failed = true;
                    return true;
                }

                // A type name keeps its first definition, so the order of the IDL files decides
                const auto loaded = std::find_if(types.begin(), types.end(),
                [&](const fastdds::dds::DynamicType::_ref_type& type)
                {
                    return type->get_name() == dynamic_type->get_name();
                });

                if (loaded != types.end())
                {
                    if (!(*loaded)->equals(dynamic_type))
                    {
                        EPROSIMA_LOG_WARNING(DDSPIPE_IDL_TYPES,
                        "Ignoring type " << dynamic_type->get_name() << " from IDL path " << idl_path
                                         << ", a different definition was already loaded.");
                        failed = true;
                    }
                    return true;
                }

                EPROSIMA_LOG_INFO(DDSPIPE_IDL_TYPES,
                "Loaded type " << dynamic_type->get_name() << " from IDL path " << idl_path << ".");

                types.push_back(dynamic_type);

                return true;
            });

        // Fast DDS already logs the cause
        if (ret != fastdds::dds::RETCODE_OK)
        {
            EPROSIMA_LOG_WARNING(DDSPIPE_IDL_TYPES,
                    "IDL path " << idl_path << " could not be fully loaded, see the previous traces.");
            failed = true;
        }
    }

    if (failed)
    {
        return utils::ReturnCode::RETCODE_ERROR;
    }

    if (types.size() == previous_size)
    {
        EPROSIMA_LOG_WARNING(DDSPIPE_IDL_TYPES, "No types were loaded from the IDL paths.");
        return utils::ReturnCode::RETCODE_NO_DATA;
    }

    return utils::ReturnCode::RETCODE_OK;
}

fastdds::dds::xtypes::TypeIdentifier resolve_type_identifier(
        const std::string& type_name,
        const fastdds::dds::xtypes::TypeIdentifier& type_identifier,
        const std::map<std::string, fastdds::dds::xtypes::TypeIdentifier>& idl_types,
        bool idl_types_priority)
{
    if (idl_types_priority || fastdds::dds::xtypes::EK_COMPLETE != type_identifier._d())
    {
        const auto idl_type = idl_types.find(type_name);

        if (idl_type != idl_types.end())
        {
            return idl_type->second;
        }
    }

    return type_identifier;
}

} /* namespace participants */
} /* namespace ddspipe */
} /* namespace eprosima */
