#ifndef GUARD_JADE_VERSION_H
#define GUARD_JADE_VERSION_H

// Project Jade (user 2026-12-31): the version and the build's commit, on the main menu's bottom-left corner and under the
// options tabs' help. jade.py build writes jade_build_id.h into the build copy; without it (tests) the commit reads "dev".
#if __has_include("jade_build_id.h")
#include "jade_build_id.h"
#endif
#ifndef JADE_BUILD_ID
#define JADE_BUILD_ID "dev"
#endif
#define JADE_VERSION "0.1"
#define JADE_VERSION_TEXT "PROJECT JADE v" JADE_VERSION " (" JADE_BUILD_ID ")"

#endif // GUARD_JADE_VERSION_H
