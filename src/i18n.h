/*
 * Remote PKG Installer NextGen
 * Copyright (c) 2025-present AldySan and contributors.
 * Licensed under the GNU General Public License v3.0. See LICENSE for details.
 *
 * Minimal UI localization (follows the PS4 system language; English fallback).
 */
#pragma once

typedef enum {
    I18N_LANG_EN = 0,
    I18N_LANG_PT = 1,
} i18n_lang_t;

typedef enum {
    STR_STATE_REGISTERED = 0,
    STR_STATE_DOWNLOADING,
    STR_STATE_PAUSED,
    STR_STATE_COMPLETED,
    STR_STATE_INSTALLED,
    STR_STATE_FAILED,
    STR_STATE_STOPPED,
    STR_STATE_UNKNOWN,

    STR_ERR_ALREADY_INSTALLED,
    STR_ERR_BGFT_UNAVAILABLE,
    STR_ERR_INVALID_STATE,

    STR_NET,
    STR_NET_ONLINE,
    STR_NET_OFFLINE,
    STR_FREE,
    STR_JOBS,

    STR_KV_VERSION,
    STR_KV_TITLE_ID,
    STR_KV_CONTENT_ID,
    STR_KV_TYPE,
    STR_KV_SIZE,
    STR_KV_TRANSFERRED,
    STR_KV_SPEED,
    STR_KV_STATE,
    STR_KV_SOURCE,
    STR_PATCH_TAG,
    STR_UNTITLED,
    STR_ERROR_LABEL,

    STR_EMPTY_TITLE,
    STR_EMPTY_HINT,
    STR_RANGE_OF,
    STR_ACTIVITY_LOG,
    STR_FOOTER_HELP,

    STR_COUNT
} i18n_str_t;

void i18n_init(void);
i18n_lang_t i18n_lang(void);
const char* i18n_tr(i18n_str_t id);
