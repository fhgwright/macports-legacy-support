/*
 * Copyright (c) 2026 Frederick H. G. Wright II <fw@fwright.net>
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

/*
 * These are dummy versions of some kdebug_trace functions, just to satisfy
 * global references.  The real versions call real functions if the underlying
 * library version is sufficiently recent, and otherwise return 0.  The
 * versions here just return 0 unconditionally.
 */

/* MP support header */
#include "MacportsLegacySupport.h"

#if __MPLS_LIB_DUMMY_KTRACE__

#include <stdint.h>

int kdebug_trace(uint32_t code,
                 uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    (void) code; (void) arg1; (void) arg2; (void) arg3; (void) arg4;
    return 0;
}

#endif  /* __MPLS_LIB_DUMMY_KTRACE__ */

#if __MPLS_LIB_DUMMY_KTRACE_STRING__

#include <stdint.h>

uint64_t kdebug_trace_string(uint32_t debugid,
                             uint64_t str_id, const char *str)
{
    (void) debugid; (void) str_id; (void) str;
    return 0;
}

#endif  /* __MPLS_LIB_DUMMY_KTRACE_STRING__ */
