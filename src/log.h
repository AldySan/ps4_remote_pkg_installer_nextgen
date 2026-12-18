/*
 * Remote PKG Installer NextGen
 * Copyright (c) 2025-present AldySan and contributors.
 * Licensed under the GNU General Public License v3.0. See LICENSE for details.
 *
 * Logging facade: kernel log (stdout on host) + dbglogger (UDP/file sink) + an
 * in-memory ring buffer served by the v2 API and shown on the dashboard.
 */
#pragma once

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <dbglogger.h>

#ifdef __PS4__
#include <orbis/libkernel.h>
#endif

/* Ring buffer sink (fixed size, no allocation; safe from any thread). */
#define LOG_RING_CAPACITY 64
#define LOG_RING_ENTRY_MAX 200

void log_ring_add(const char* level, const char* fmt, ...);

/* Copies the entry at index (0 = oldest) into out; false when exhausted.
 * Use log_ring_count() for iteration. */
bool log_ring_get(int index, char* out, size_t outsz);
int log_ring_count(void);

static inline __attribute__((format(printf, 2, 3)))
void log_write(const char* level, const char* fmt, ...)
{
    char line[2048];
    va_list ap;
    int prefix = snprintf(line, sizeof(line), "[%s] ", level);
    if (prefix < 0 || (size_t)prefix >= sizeof(line) - 1) {
        return;
    }

    /* Keep room for a newline even when the message is truncated. */
    size_t available = sizeof(line) - prefix - 1;
    va_start(ap, fmt);
    int n = vsnprintf(line + prefix, available, fmt, ap);
    va_end(ap);
    if (n < 0) {
        return;
    }

    size_t end = prefix + ((size_t)n < available ? (size_t)n : available - 1);
    line[end] = '\n';
    line[end + 1] = '\0';
#ifdef __PS4__
    sceKernelDebugOutText(0, line);
#else
    printf("%s", line);
#endif

    /* dbglogger adds its own newline. The ring stores the level separately. */
    line[end] = '\0';
    dbglogger_log("%s", line);
    log_ring_add(level, "%s", line + prefix);
}

#define LOG_INFO(...)  log_write("INFO", __VA_ARGS__)
#define LOG_WARN(...)  log_write("WARN", __VA_ARGS__)
#define LOG_ERROR(...) log_write("ERROR", __VA_ARGS__)
#define LOG_DEBUG(...) log_write("DEBUG", __VA_ARGS__)
