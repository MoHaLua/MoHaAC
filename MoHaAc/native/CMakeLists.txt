cmake_minimum_required(VERSION 3.10)
project(MoHaAntiCheatEnterprise)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /O2 /MT /GL /guard:cf /EHsc")

add_library(MoHaAntiCheatEnterprise SHARED main.cpp)

target_link_libraries(MoHaAntiCheatEnterprise PRIVATE
    iphlpapi.lib
    psapi.lib
    wbemuuid.lib
    advapi32.lib
    crypt32.lib
    dbghelp.lib
    winmm.lib
    ws2_32.lib
    bcrypt.lib
)

target_include_directories(MoHaAntiCheatEnterprise PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/sdk
)

set_target_properties(MoHaAntiCheatEnterprise PROPERTIES
    PREFIX ""
    SUFFIX ".dll"
    COMPILE_FLAGS "/guard:cf"
    LINK_FLAGS "/GUARD:CF"
)

install(TARGETS MoHaAntiCheatEnterprise DESTINATION ${CMAKE_SOURCE_DIR}/build/)
