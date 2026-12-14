# Iter Vehemens ad Necem (IVAN) -- CMake build system
#
# Port of the original GNU Autotools build (configure.in / Makefile.am),
# which was removed from the tree once this port was validated (the old
# Autotools, MSVC .dsp/.dsw and MinGW build files are still in git history;
# ivandj.mak is kept for the DJGPP/DOS build).

cmake_minimum_required(VERSION 3.20)

# The game has no version number: it identifies itself by the git commit it
# was built from (see cmake/IvanVersion.cmake and Main/Include/version.h).
project(ivan LANGUAGES CXX)

include(GNUInstallDirs)

# ----------------------------------------------------------------- options ---

option(IVAN_WIZARD "Enable wizard (cheat/debug) mode, as the old Windows builds did" OFF)
option(IVAN_WILDERNESS_TEST
        "Build the --wildernesstest diagnostic mode that generates and validates wilderness maps headlessly"
        OFF)
set(IVAN_VERSION_OVERRIDE "" CACHE STRING
    "Fixed version string to show instead of the git commit, for builds outside a git checkout")
option(IVAN_PORTABLE
       "Linux/macOS: find Script/ and Graphics/ next to the executable, and keep highscores and bones in ~/IvanSave/, so the game runs from wherever it is unpacked (Windows and DOS builds always work this way)"
       OFF)
option(IVAN_INSTALL_PERMS
       "On install: additionally chown/chgrp the highscore file, Bones/ and the binary to the 'games' group and set the binary's setgid bit (needs root)"
       OFF)

# The game bakes these paths into the binary (game::GetGameDir() returns
# DATADIR "/ivan/", HIGH_SCORE_FILENAME is LOCAL_STATE_DIR "/ivan-highscore.scores"),
# so they must be absolute paths decided at configure time -- just like the old
# configure did with -DDATADIR / -DLOCAL_STATE_DIR.
set(IVAN_DATADIR "${CMAKE_INSTALL_FULL_DATADIR}" CACHE PATH
    "Absolute directory whose ivan/ subdirectory holds Script/ and Graphics/ (compiled in as DATADIR)")
set(IVAN_LOCALSTATEDIR "${CMAKE_INSTALL_FULL_LOCALSTATEDIR}/ivan" CACHE PATH
    "Absolute directory for the highscore file and Bones/ (compiled in as LOCAL_STATE_DIR)")

# The code is C++98 era, but it has always been built with whatever the
# compiler default happened to be (gnu++20 with GCC 16). Pinning a standard
# keeps future default bumps from breaking the build; 17 is old and stable
# enough to be supported by every compiler that can build this project, and
# the whole tree has been verified to compile with it.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

# ----------------------------------------------------------------- backend ---

# Which FeLib video/input backend to build: the folder name under
# FeLib/Source/backends/. (The djgpp/DOS backend is built with ivandj.mak,
# not this build system, since it needs the DJGPP toolchain.)
set(IVAN_BACKEND "sdl3" CACHE STRING "FeLib video/input backend folder")
set_property(CACHE IVAN_BACKEND PROPERTY STRINGS sdl12 sdl2 sdl3)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/FeLib/Source/backends/${IVAN_BACKEND}/video.cpp")
  message(FATAL_ERROR
          "IVAN: unknown IVAN_BACKEND '${IVAN_BACKEND}': "
          "FeLib/Source/backends/${IVAN_BACKEND}/video.cpp not found")
endif()

message(STATUS "IVAN: backend: ${IVAN_BACKEND}")

# ------------------------------------------------------- shared build flags ---

# Carried by every target: the chosen backend's libraries plus the
# definitions the original Autotools configure step put into CPPFLAGS
# (applied to FeLib and the game alike).
add_library(ivan_build_flags INTERFACE)

# Each backend contributes its own find_package() calls and link libraries
# through the backend.cmake fragment stored inside its folder.
include("${CMAKE_CURRENT_SOURCE_DIR}/FeLib/Source/backends/${IVAN_BACKEND}/backend.cmake")

if(IVAN_BACKEND MATCHES "^sdl")
  # USE_SDL no longer gates any graphics/input code; only the leftover
  # SDL includes in femain.cpp (the Win32 SDL_main remap) are behind it.
  target_compile_definitions(ivan_build_flags INTERFACE USE_SDL)
endif()

# Only the Linux/macOS code paths use these; Windows and DOS builds look
# for their files relative to the current directory. On Windows a DATADIR
# macro would also clash with the DATADIR type in <objidl.h>.
if(UNIX)
  target_compile_definitions(ivan_build_flags INTERFACE
    "DATADIR=\"${IVAN_DATADIR}\""
    "LOCAL_STATE_DIR=\"${IVAN_LOCALSTATEDIR}\""
  )
endif()

if(IVAN_WIZARD)
  target_compile_definitions(ivan_build_flags INTERFACE WIZARD)
endif()

if(IVAN_PORTABLE AND UNIX)
  target_compile_definitions(ivan_build_flags INTERFACE IVAN_PORTABLE)
endif()

if(IVAN_WILDERNESS_TEST)
  # The diagnostic drives the game through POSIX process, environment and file
  # APIs (mkdtemp, fork/exec, dirent, setenv), so it is not portable to the
  # Windows/DOS builds. Say so at configure time instead of failing to compile.
  if(WIN32)
    message(FATAL_ERROR
            "IVAN_WILDERNESS_TEST=ON is only supported on POSIX platforms; "
            "the diagnostic uses fork/exec, mkdtemp and dirent.")
  endif()

  target_compile_definitions(ivan_build_flags INTERFACE WILDERNESS_TEST_HARNESS)
endif()

if(UNIX)
  target_compile_definitions(ivan_build_flags INTERFACE LINUX _GNU_SOURCE=1 _REENTRANT)
endif()

if(WIN32)
  target_compile_definitions(ivan_build_flags INTERFACE WIN32)
endif()

if(MSVC)
  target_compile_definitions(ivan_build_flags INTERFACE VC)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  # felibdef.h uses this for NO_ALIGNMENT / NO_RETURN / LIKE_PRINTF.
  target_compile_definitions(ivan_build_flags INTERFACE GCC)
  target_compile_options(ivan_build_flags INTERFACE -Wall -Wextra)
endif()

# ------------------------------------------------------------------ targets ---

add_subdirectory(FeLib)
add_subdirectory(Main)

# ------------------------------------------------- runnable-from-build-tree ---

# When the paths above point inside the build tree (see the "dev" preset) the
# game can be run without installing: set up the same data/state layout that
# "make install" would have created.
set(_ivan_dev FALSE)
foreach(_ivan_path IN ITEMS "${IVAN_DATADIR}" "${IVAN_LOCALSTATEDIR}")
  string(FIND "${_ivan_path}" "${CMAKE_BINARY_DIR}" _ivan_pos)
  if(_ivan_pos EQUAL 0)
    set(_ivan_dev TRUE)
  endif()
endforeach()

if(_ivan_dev)
  file(MAKE_DIRECTORY "${IVAN_DATADIR}/ivan")
  foreach(_ivan_dir Script Graphics)
    if(NOT EXISTS "${IVAN_DATADIR}/ivan/${_ivan_dir}")
      file(CREATE_LINK "${CMAKE_CURRENT_SOURCE_DIR}/${_ivan_dir}"
                       "${IVAN_DATADIR}/ivan/${_ivan_dir}" SYMBOLIC)
    endif()
  endforeach()

  # The game only creates Bones/ under $HOME-relative paths on Linux, so give
  # it a writable state directory and an (empty, like "touch") highscore file.
  file(MAKE_DIRECTORY "${IVAN_LOCALSTATEDIR}/Bones")
  if(NOT EXISTS "${IVAN_LOCALSTATEDIR}/ivan-highscore.scores")
    file(WRITE "${IVAN_LOCALSTATEDIR}/ivan-highscore.scores" "")
  endif()

  message(STATUS "IVAN: dev layout in build tree -- data: ${IVAN_DATADIR}/ivan, state: ${IVAN_LOCALSTATEDIR}")
endif()

# ----------------------------------------------------------------- install ---

# Data files, as in the original Autotools build (Script/ and Graphics/).
install(DIRECTORY Script/
        DESTINATION ${CMAKE_INSTALL_DATADIR}/ivan/Script
        FILES_MATCHING PATTERN "*.dat")

install(DIRECTORY Graphics/
        DESTINATION ${CMAKE_INSTALL_DATADIR}/ivan/Graphics
        FILES_MATCHING PATTERN "*.pcx" PATTERN "*.bmp")

# The old install-data-local rule: the state-directory layout (Bones/ and the
# highscore file) is always set up on UNIX, best-effort; chown/chgrp to the
# "games" group and the setgid binary bit are optional (IVAN_INSTALL_PERMS)
# because they need root.
if(UNIX)
  configure_file(cmake/InstallPermissions.cmake.in
                 ${CMAKE_BINARY_DIR}/cmake/InstallPermissions.cmake @ONLY)
  install(SCRIPT ${CMAKE_BINARY_DIR}/cmake/InstallPermissions.cmake)
elseif(IVAN_INSTALL_PERMS)
  message(WARNING "IVAN_INSTALL_PERMS is only supported on UNIX, ignoring it.")
endif()
