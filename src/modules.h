/*
 * Remote PKG Installer NextGen
 * Copyright (c) 2025-present AldySan and contributors.
 * Licensed under the GNU General Public License v3.0. See LICENSE for details.
 *
 * System module loading and availability checks.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

bool modules_load(void);
bool modules_is_loaded(uint32_t module_id);
