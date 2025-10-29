# Copyright (C) 2016+ AzerothCore <www.azerothcore.org>
# Copyright (C) 2025+ Boss Bounty System
#
# This file is free software; as a special exception the author gives
# unlimited permission to copy and/or distribute it, with or without
# modifications, as long as this notice is preserved.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
# implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

#
# Boss Bounty System Module
#
# Adds daily and weekly boss bounties with challenging modifiers,
# enhanced rewards, and a token-based vendor system.
#

# Module metadata
AC_ADD_SCRIPT_LOADER(
    "BossBountyLoader"
    "${CMAKE_CURRENT_LIST_DIR}/src/BossBountyLoader.cpp"
)

# Source files
CU_SET_PATH("CMAKE_BOSS_BOUNTY_DIR" "${CMAKE_CURRENT_LIST_DIR}")

AC_ADD_SCRIPT(
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyMgr.cpp"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyWorldScript.cpp"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyCreatureScript.cpp"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyCommandScript.cpp"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyLootScript.cpp"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyBoardScript.cpp"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyVendorScript.cpp"
)

# Header files (for IDE organization)
AC_ADD_SCRIPT(
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyMgr.h"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyStructs.h"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyWorldScript.h"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyCreatureScript.h"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyCommandScript.h"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyLootScript.h"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyBoardScript.h"
    "${CMAKE_BOSS_BOUNTY_DIR}/src/BountyVendorScript.h"
)

# Configuration file
AC_ADD_CONFIG_FILE(
    "${CMAKE_BOSS_BOUNTY_DIR}/conf/BossBounty.conf.dist"
)

# Module info
message(STATUS "Boss Bounty System module added")
