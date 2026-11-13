include( FetchContent )

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        15460959cbbfa20e66ef0b5ab497367e47fc0a04 #origin/v1.12.0
    #GIT_SHALLOW    ON
)

FetchContent_MakeAvailable( googletest )

FetchContent_Declare(
    luabind
    GIT_REPOSITORY https://github.com/vilarion/luabind.git
    GIT_TAG        a9287d342c70a37b68beca694ee75f2d5c747db4 #origin/master
    #GIT_SHALLOW    ON
    PATCH_COMMAND  git checkout -- CMakeLists.txt && git apply --reject --ignore-space-change --ignore-whitespace "${CMAKE_CURRENT_SOURCE_DIR}/luabind.patch"
)

set( LUABIND_USE_CXX11 true )
set( LUABIND_DYNAMIC_LINK false )
if( CMAKE_CXX_COMPILER_ID STREQUAL "GNU" )
    string( REPLACE "-O3" "-O2" CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}" )
endif()
FetchContent_MakeAvailable( luabind )

set( LUABIND_FOUND 1 CACHE BOOL "Luabind found" FORCE )
set( LUABIND_INCLUDE_DIRS "${luabind_SOURCE_DIR};${luabind_BINARY_DIR};${Boost_INCLUDE_DIRS};${LUA_INCLUDE_DIR}" CACHE STRING "Include directories for Luabind library" FORCE )
set( LUABIND_LIBRARIES "luabind;${LUA_LIBRARIES}" CACHE STRING "Link libraries for Luabind library" FORCE )

FetchContent_Declare(
    range_v3
    GIT_REPOSITORY https://github.com/ericniebler/range-v3.git
    GIT_TAG        0.12.0
    #GIT_SHALLOW    ON
)

if( NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
    set( CMAKE_BUILD_TYPE "Release" )
endif()
FetchContent_MakeAvailable( range_v3 )

FetchContent_Declare(
    pqxx
    GIT_REPOSITORY https://github.com/jtv/libpqxx.git
    GIT_TAG        7.9.2
    #GIT_SHALLOW    ON
)

if( NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
    set( CMAKE_BUILD_TYPE "Release" )
endif()
set( SKIP_BUILD_TEST on )
set( BUILD_SHARED_LIBS off )
FetchContent_MakeAvailable( pqxx )

set( PQXX_FOUND 1 CACHE BOOL "libpqxx found" FORCE )
set( PQXX_INCLUDE_DIRS "${pqxx_SOURCE_DIR};${pqxx_BINARY_DIR}" CACHE STRING "Include directories for pqxx library" FORCE )
set( PQXX_LIBRARIES "pqxx" CACHE STRING "Link libraries for pqxx library" FORCE )
set( PQXX_VERSION_STRING "7.9.2" )
