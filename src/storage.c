/*
 * Remote PKG Installer NextGen
 * Copyright (c) 2025-present AldySan and contributors.
 * Licensed under the GNU General Public License v3.0. See LICENSE for details.
 */
#include "storage.h"
#include "log.h"

#include <errno.h>
#include <string.h>
#include <time.h>

#ifdef __PS4__
#include <fcntl.h>
#include <sys/statfs.h>
#include <unistd.h>
#else
#include <sys/statvfs.h>
#endif

#define STORAGE_MOUNT "/data"

/* The dashboard reads the free space every frame; filesystem queries are a
 * kernel round-trip, so values are cached for five seconds instead. */
#define STORAGE_CACHE_S 5.0

static bool s_cache_valid = false;
static uint64_t s_free_cached = 0;
static uint64_t s_total_cached = 0;
static double s_cache_at = 0.0;

static double mono_sec(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1000000000.0;
}

static bool storage_refresh(void)
{
    double now = mono_sec();

    if (s_cache_valid && now - s_cache_at < STORAGE_CACHE_S) {
        return true;
    }

#ifdef __PS4__
    struct statfs st;
    int fd;
    int rv;
    int saved_errno;
    uint64_t blk;
    uint64_t avail_blks;

    memset(&st, 0, sizeof(st));
    /* OpenOrbis/musl's statvfs() returns 0 without filling buf, and its
     * statfs() wrapper returns fd instead of fstatfs()'s status. */
    fd = open(STORAGE_MOUNT, O_RDONLY);
    if (fd < 0) {
        LOG_WARN("open(" STORAGE_MOUNT ") failed (errno=%d)", errno);
        return false;
    }
    rv = fstatfs(fd, &st);
    saved_errno = errno;
    close(fd);
    if (rv != 0) {
        LOG_WARN("fstatfs(" STORAGE_MOUNT ") failed (errno=%d)", saved_errno);
        return false;
    }
    blk = st.f_bsize;
    if (blk == 0 || st.f_blocks == 0) {
        LOG_WARN("fstatfs(" STORAGE_MOUNT ") returned empty geometry");
        return false;
    }
    avail_blks = (st.f_bavail > 0) ? (uint64_t)st.f_bavail : 0;
    s_free_cached = avail_blks * blk;
    s_total_cached = st.f_blocks * blk;
#else
    struct statvfs st;

    memset(&st, 0, sizeof(st));
    if (statvfs(STORAGE_MOUNT, &st) != 0) {
        LOG_WARN("statvfs(" STORAGE_MOUNT ") failed (errno=%d)", errno);
        return false;
    }
    s_free_cached = (uint64_t)st.f_bavail * (uint64_t)st.f_frsize;
    s_total_cached = (uint64_t)st.f_blocks * (uint64_t)st.f_frsize;
#endif

    s_cache_at = now;
    s_cache_valid = true;
    return true;
}

bool storage_get_free(uint64_t* free_bytes)
{
    if (!free_bytes || !storage_refresh()) {
        return false;
    }
    *free_bytes = s_free_cached;
    return true;
}

bool storage_get_total(uint64_t* total_bytes)
{
    if (!total_bytes || !storage_refresh()) {
        return false;
    }
    *total_bytes = s_total_cached;
    return true;
}
