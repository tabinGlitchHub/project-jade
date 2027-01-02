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
// Semantic versioning (user 2026-12-31): MAJOR.MINOR.PATCH. Every change raises it: PATCH for a fix, MINOR for a new
// feature or a gameplay change (PATCH back to 0), MAJOR stays 0 until the first full release. jade/CHANGELOG.md lists them.
// "PROJECT JADE" was left out so the commit fits the corner.
#define JADE_VERSION "0.14.0"
#define JADE_VERSION_TEXT "v" JADE_VERSION " (" JADE_BUILD_ID ")"

#endif // GUARD_JADE_VERSION_H
