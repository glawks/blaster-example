# blaster-example: RACRL's Blaster (GPL-3.0-or-later, see LICENSE and notices/) as a custom weapon
# of the openrac-weapons framework, through its service (include/openrac-weapons/service.h, MIT, a
# copy of the framework's header). CHANGES.md lists every change from RACRL's mod.
# Windows only: its asset loader reads the prepared RaC1 data with Win32 file calls.
#
#   python tools\fetch_sdk.py     (or build.cmd, which does everything)
cmake_minimum_required(VERSION 3.20)
project(blaster_example LANGUAGES C CXX)

if(MSVC)
  add_compile_options(/utf-8)
endif()

# The SDK: the release sdk.lock pins (tools/fetch_sdk.py puts it in .sdk/); OPENRAC_SDK=<dir> (an
# unpacked SDK) or OpenRACMod_DIR=<dir>/cmake for another.
if(NOT OpenRACMod_DIR)
  if(DEFINED OPENRAC_SDK)
    set(OpenRACMod_DIR "${OPENRAC_SDK}/cmake")
  else()
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/sdk.lock" lock)
    string(JSON sdk_version GET "${lock}" version)
    set(OpenRACMod_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.sdk/openrac-mod-sdk-${sdk_version}/cmake")
    if(NOT EXISTS "${OpenRACMod_DIR}/OpenRACModConfig.cmake")
      message(FATAL_ERROR "No OpenRAC mod SDK ${sdk_version}: run python tools/fetch_sdk.py first "
                          "(or pass -DOPENRAC_SDK=<an unpacked SDK>)")
    endif()
  endif()
endif()
find_package(OpenRACMod 1.42 REQUIRED)

openrac_add_mod(racrl_blaster MANIFEST openrac-mod.json SOURCES
  src/blaster_mod.c)
target_include_directories(racrl_blaster PRIVATE ${PROJECT_SOURCE_DIR}/include)
if(MSVC)
  # RACRL declares sprintf itself (no stdio.h); the UCRT keeps the linkable one here.
  target_link_libraries(racrl_blaster PRIVATE legacy_stdio_definitions)
  # Its C is written for clang: keep MSVC's level-1 warnings only.
  target_compile_options(racrl_blaster PRIVATE /W1)
endif()
# The packager takes only the manifest, the library and README*/LICENSE* files: the falloff
# billboard is written out by the mod itself (src/local_files.h) and RACRL's notices travel in
# LICENSE-THIRD-PARTY.txt. The assets folder (the Weapons-screen picture) is copied in beside the
# manifest.
add_custom_command(TARGET racrl_blaster POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/assets ${CMAKE_BINARY_DIR}/package/racrl_blaster/assets)
