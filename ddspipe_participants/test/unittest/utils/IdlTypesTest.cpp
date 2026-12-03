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

#include <cpp_utils/testing/gtest_aux.hpp>
#include <gtest/gtest.h>

#include <map>
#include <string>
#include <vector>

#include <fastdds/dds/xtypes/dynamic_types/DynamicType.hpp>
#include <fastdds/dds/xtypes/dynamic_types/DynamicTypeMember.hpp>
#include <fastdds/dds/xtypes/type_representation/detail/dds_xtypes_typeobject.hpp>

#include <cpp_utils/ReturnCode.hpp>

#include <ddspipe_participants/utils/idl_types.hpp>

using namespace eprosima;
using namespace eprosima::ddspipe;

/**
 * Only the structures of an IDL file are loaded.
 */
TEST(IdlTypesTest, load_struct_types)
{
    std::vector<fastdds::dds::DynamicType::_ref_type> types;

    ASSERT_EQ(utils::ReturnCode::RETCODE_OK, participants::load_idl_types({"idl/Structs.idl"}, {}, types));

    ASSERT_EQ(2u, types.size());
    EXPECT_EQ("First", types[0]->get_name().to_string());
    EXPECT_EQ("Second", types[1]->get_name().to_string());
}

/**
 * A file that does not exist loads nothing and is reported.
 */
TEST(IdlTypesTest, load_missing_file)
{
    std::vector<fastdds::dds::DynamicType::_ref_type> types;

    EXPECT_NE(utils::ReturnCode::RETCODE_OK, participants::load_idl_types({"idl/DoesNotExist.idl"}, {}, types));
    EXPECT_TRUE(types.empty());
}

/**
 * A file without structures loads no types.
 */
TEST(IdlTypesTest, load_without_structs)
{
    std::vector<fastdds::dds::DynamicType::_ref_type> types;

    EXPECT_EQ(utils::ReturnCode::RETCODE_NO_DATA, participants::load_idl_types({"idl/NoStructs.idl"}, {}, types));
    EXPECT_TRUE(types.empty());
}

/**
 * A type name keeps the definition of the first file, and a different one is reported.
 */
TEST(IdlTypesTest, load_keeps_first_definition)
{
    std::vector<fastdds::dds::DynamicType::_ref_type> types;

    EXPECT_EQ(utils::ReturnCode::RETCODE_ERROR,
            participants::load_idl_types({"idl/Structs.idl", "idl/DifferentFirst.idl"}, {}, types));

    ASSERT_EQ(2u, types.size());
    ASSERT_EQ("First", types[0]->get_name().to_string());

    fastdds::dds::DynamicTypeMember::_ref_type member;
    EXPECT_EQ(fastdds::dds::RETCODE_OK, types[0]->get_member_by_name(member, "value"));
}

/**
 * The type loaded from IDL is chosen by priority, or when the endpoint did not share its complete type.
 */
TEST(IdlTypesTest, resolve_type_identifier)
{
    fastdds::dds::xtypes::EquivalenceHash hash {};

    hash[0] = 1;
    fastdds::dds::xtypes::TypeIdentifier idl_identifier;
    idl_identifier.equivalence_hash(hash);

    hash[0] = 2;
    fastdds::dds::xtypes::TypeIdentifier complete_identifier;
    complete_identifier.equivalence_hash(hash);

    fastdds::dds::xtypes::TypeIdentifier minimal_identifier;
    minimal_identifier.equivalence_hash(hash);
    minimal_identifier._d(fastdds::dds::xtypes::EK_MINIMAL);

    const fastdds::dds::xtypes::TypeIdentifier no_identifier;

    const std::map<std::string, fastdds::dds::xtypes::TypeIdentifier> idl_types {{"Loaded", idl_identifier}};

    // With priority, the type loaded from IDL is always chosen
    EXPECT_EQ(idl_identifier, participants::resolve_type_identifier("Loaded", complete_identifier, idl_types, true));

    // Without priority, only when the endpoint did not share its complete type
    EXPECT_EQ(complete_identifier,
            participants::resolve_type_identifier("Loaded", complete_identifier, idl_types, false));
    EXPECT_EQ(idl_identifier, participants::resolve_type_identifier("Loaded", minimal_identifier, idl_types, false));
    EXPECT_EQ(idl_identifier, participants::resolve_type_identifier("Loaded", no_identifier, idl_types, false));

    // A type not loaded from IDL keeps the one of the endpoint
    EXPECT_EQ(complete_identifier,
            participants::resolve_type_identifier("NotLoaded", complete_identifier, idl_types, true));
    EXPECT_EQ(no_identifier, participants::resolve_type_identifier("NotLoaded", no_identifier, idl_types, true));
}

int main(
        int argc,
        char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
