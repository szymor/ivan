# The IVAN game executable (from the original project layout).
#
# Do NOT glob this directory. Only the files below are compiled; the other
# *.cpp files in Source/ are textually #included by the *set.cpp files
# (charset.cpp does #include "char.cpp", itemset.cpp includes item.cpp, ...),
# exactly as the original Autotools build split them. A glob would compile
# those twice and fail at link time with duplicate symbols.
#
# wildernesstest.cpp is the guarded `--wildernesstest` diagnostic, a separate
# translation unit so main.cpp stays small; with -DIVAN_WILDERNESS_TEST=OFF it
# compiles to nothing.

add_executable(ivan
  Source/actset.cpp
  Source/areaset.cpp
  Source/charset.cpp
  Source/charsset.cpp
  Source/command.cpp
  Source/coreset.cpp
  Source/dataset.cpp
  Source/dungeon.cpp
  Source/game.cpp
  Source/godset.cpp
  Source/iconf.cpp
  Source/id.cpp
  Source/igraph.cpp
  Source/itemset.cpp
  Source/levelset.cpp
  Source/main.cpp
  Source/wildernesstest.cpp
  Source/materset.cpp
  Source/message.cpp
  Source/object.cpp
  Source/roomset.cpp
  Source/script.cpp
  Source/slotset.cpp
  Source/trapset.cpp
  Source/wmapset.cpp
  Source/wskill.cpp
)

target_include_directories(ivan PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_link_libraries(ivan PRIVATE FeLib)

# IVAN_VERSION: the git commit, regenerated on every build (not only at
# configure time), so the game never shows a stale hash. The header only
# changes when the version does, and only the files that include version.h
# recompile then.
set(IVAN_VERSION_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

add_custom_target(ivan_version
  COMMAND ${CMAKE_COMMAND}
          -DIVAN_SOURCE_DIR=${PROJECT_SOURCE_DIR}
          -DIVAN_VERSION_FILE=${IVAN_VERSION_DIR}/ivanversion.h
          -DIVAN_VERSION_OVERRIDE=${IVAN_VERSION_OVERRIDE}
          -P ${PROJECT_SOURCE_DIR}/cmake/IvanVersion.cmake
  BYPRODUCTS ${IVAN_VERSION_DIR}/ivanversion.h
  COMMENT "Checking the IVAN version (git commit)"
  VERBATIM
)

add_dependencies(ivan ivan_version)
target_include_directories(ivan PRIVATE ${IVAN_VERSION_DIR})
target_compile_definitions(ivan PRIVATE IVAN_HAVE_VERSION_HEADER)

# Keep the binary at the top of the build tree (build/ivan), not build/Main/.
set_target_properties(ivan PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

if(WIN32)
  # Windowed application with the icon, as the original Windows builds did.
  target_sources(ivan PRIVATE Resource/Ivan.rc)
  set_target_properties(ivan PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

install(TARGETS ivan RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
