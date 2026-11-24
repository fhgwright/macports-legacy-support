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

/* MP support header */
#include "MacportsLegacySupport.h"

#if __MPLS_LIB_SUPPORT_ATOMIC_INCDEC__

/*
 * The eight functions here are provided by Apple for all OS versions, but
 * originally just as inline wrappers around the more general functions,
 * becoming library functions in 10.10.  Providing them as library functions
 * here allows programs built for 10.10+ to run under <10.10, by patching
 * the libSystem reference.
 */

/* Get the SDK version */
#include <_macports_extras/sdkversion.h>

/* The arg is only declared volatile in 10.5+ */
#if __MPLS_SDK_MAJOR >= 1050
#define VOLATILE volatile
#else
#define VOLATILE
#endif

#include <stdint.h>

/* Fake out the inline declarations in the Apple header. */
#define OSAtomicIncrement32 __MPLS_hide_OSAtomicIncrement32__
#define OSAtomicIncrement32Barrier __MPLS_hide_OSAtomicIncrement32Barrier__
#define OSAtomicDecrement32 __MPLS_hide_OSAtomicDecrement32__
#define OSAtomicDecrement32Barrier __MPLS_hide_OSAtomicDecrement32Barrier__
#define OSAtomicIncrement64 __MPLS_hide_OSAtomicIncrement64__
#define OSAtomicIncrement64Barrier __MPLS_hide_OSAtomicIncrement64Barrier__
#define OSAtomicDecrement64 __MPLS_hide_OSAtomicDecrement64__
#define OSAtomicDecrement64Barrier __MPLS_hide_OSAtomicDecrement64Barrier__

#include <libkern/OSAtomic.h>

/* Restore the normal naming. */
#undef OSAtomicIncrement32
#undef OSAtomicIncrement32Barrier
#undef OSAtomicDecrement32
#undef OSAtomicDecrement32Barrier
#undef OSAtomicIncrement64
#undef OSAtomicIncrement64Barrier
#undef OSAtomicDecrement64
#undef OSAtomicDecrement64Barrier

/* Now provide the non-inline defintions. */

int32_t OSAtomicIncrement32(VOLATILE int32_t *__theValue)
  {return OSAtomicAdd32(1, __theValue);}

int32_t OSAtomicIncrement32Barrier(VOLATILE int32_t *__theValue)
  {return OSAtomicAdd32Barrier(1, __theValue);}

int32_t OSAtomicDecrement32(VOLATILE int32_t *__theValue)
  {return OSAtomicAdd32(-1, __theValue);}

int32_t OSAtomicDecrement32Barrier(VOLATILE int32_t *__theValue)
  {return OSAtomicAdd32Barrier(-1, __theValue);}

#if __MPLS_LIB_SUPPORT_ATOMIC_INCDEC64__

int64_t OSAtomicIncrement64(VOLATILE int64_t *__theValue)
  {return OSAtomicAdd64(1, __theValue);}

int64_t OSAtomicIncrement64Barrier(VOLATILE int64_t *__theValue)
  {return OSAtomicAdd64Barrier(1, __theValue);}

int64_t OSAtomicDecrement64(VOLATILE int64_t *__theValue)
  {return OSAtomicAdd64(-1, __theValue);}

int64_t OSAtomicDecrement64Barrier(VOLATILE int64_t *__theValue)
  {return OSAtomicAdd64Barrier(-1, __theValue);}

#endif  /* __MPLS_LIB_SUPPORT_ATOMIC_INCDEC64__ */

#endif  /* __MPLS_LIB_SUPPORT_ATOMIC_INCDEC__ */
