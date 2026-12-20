include( FetchContent )

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        15460959cbbfa20e66ef0b5ab497367e47fc0a04 #origin/v1.12.0
    #GIT_SHALLOW    ON
)

FetchContent_GetProperties( googletest )
if( NOT googletest_POPULATED )
    FetchContent_MakeAvailable( googletest )
endif()

FetchContent_Declare(
    luabind
    GIT_REPOSITORY https://github.com/vilarion/luabind.git
    GIT_TAG        a9287d342c70a37b68beca694ee75f2d5c747db4 #origin/master
    #GIT_SHALLOW    ON
    PATCH_COMMAND  patch -p1 -i "${CMAKE_CURRENT_SOURCE_DIR}/luabind.patch"
)

set( LUABIND_USE_CXX11 ON CACHE BOOL "" FORCE )
set( LUABIND_DYNAMIC_LINK OFF CACHE BOOL "" FORCE )
set( BUILD_STATIC ON CACHE BOOL "" FORCE )
set( BUILD_SHARED OFF CACHE BOOL "" FORCE )

if( CMAKE_CXX_COMPILER_ID STREQUAL "GNU" )
    string( REPLACE "-O3" "-O2" CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE}" )
endif()

FetchContent_MakeAvailable( luabind )

FetchContent_Declare(
    range_v3
    GIT_REPOSITORY https://github.com/ericniebler/range-v3.git
    GIT_TAG        a81477931a8aa2ad025c6bda0609f38e09e4d7ec #origin/0.12.0
    #GIT_SHALLOW    ON
)

FetchContent_GetProperties( range_v3 )
if( NOT range_v3_POPULATED )
    FetchContent_MakeAvailable( range_v3 )
    if( NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
        set( CMAKE_BUILD_TYPE "Release" )
    endif()
endif()

FetchContent_Declare(
    pqxx
    GIT_REPOSITORY https://github.com/jtv/libpqxx.git
    GIT_TAG        92e7d64a3ee91abcecbd5182096a8d8d36de12c0 #master/8.0.2
    #GIT_SHALLOW    ON
)

FetchContent_GetProperties( pqxx )
if( NOT pqxx_POPULATED )
    FetchContent_MakeAvailable( pqxx )
    if( NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
        set( CMAKE_BUILD_TYPE "Release" )
    endif()
    set( SKIP_BUILD_TEST on )
    set( BUILD_SHARED_LIBS off )
endif()

set( PQXX_FOUND 1 CACHE BOOL "libpqxx found" FORCE )
set( PQXX_INCLUDE_DIRS "${pqxx_SOURCE_DIR};${pqxx_BINARY_DIR}" CACHE STRING "Include directories for pqxx library" FORCE )
set( PQXX_LIBRARIES "pqxx" CACHE STRING "Link libraries for pqxx library" FORCE )
set( PQXX_VERSION_STRING "8.0.2" )
