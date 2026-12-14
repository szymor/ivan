/*
 *
 *  Iter Vehemens ad Necem (IVAN)
 *  Copyright (C) Timo Kiviluoto
 *  Released under the GNU General
 *  Public License
 *
 *  See LICENSING which should be included
 *  along with this file for more details
 *
 */

#ifndef __VERSION_H__
#define __VERSION_H__

/* IVAN_VERSION is the git commit the game was built from (for example
   "f821532", or "f821532-dirty" with uncommitted changes). The CMake build
   generates it into ivanversion.h on every build (see cmake/IvanVersion.cmake);
   builds without that step, such as ivandj.mak, get "unknown".

   Include this only where the version is shown, so a new commit recompiles
   just those files. */

#ifdef IVAN_HAVE_VERSION_HEADER
#include "ivanversion.h"
#endif

#ifndef IVAN_VERSION
#define IVAN_VERSION "unknown"
#endif

#endif
