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
 * This provides a generic test for functions where full-blown functional
 * tests are deemed not wothwhile.  It simply verifies that the listed
 * symbols are available.  Since we use dlsym() to do this, we need to
 * suppress the statically-linked version of this test.
 *
 * The atomic functions are just library implementations identical to
 * Apple's inline implementations.
 *
 * The kdebug_trace* functions are just dummies.
 */

#include <dlfcn.h>
#include <libgen.h>
#include <stdio.h>
#include <string.h>

#include <sys/sysctl.h>

#include <_macports_extras/targetos.h>

/* sysctl to check whether we're running natively (non-ppc only) */
#define SYSCTL_NATIVE "sysctl.proc_native"

/* Defs for pointer formatting */
#if defined(__LP64__) && __LP64__
#define PTR_FMT "%016llX"
typedef unsigned long long ptrint_t;
#else
#define PTR_FMT "%08X"
typedef unsigned int ptrint_t;
#endif

const char * const func_names[] = {
    "OSAtomicIncrement32",
    "OSAtomicIncrement32Barrier",
    "OSAtomicDecrement32",
    "OSAtomicDecrement32Barrier",
#if !defined(__ppc__)
    "OSAtomicIncrement64",
    "OSAtomicIncrement64Barrier",
    "OSAtomicDecrement64",
    "OSAtomicDecrement64Barrier",
#endif
    "kdebug_trace",
    "kdebug_trace_string",
    };
#define NUM_FUNCS (sizeof(func_names) / sizeof(func_names[0]))

#if defined(__ppc__)

/* Test whether running under Rosetta */
/* -1 no, 1 yes */
static int
check_rosetta(void)
{
  int native;
  size_t native_sz = sizeof(native);
  static int rosetta = 0;

  if (rosetta) return rosetta;

  /* Check for Rosetta 1 */
  if (sysctlbyname(SYSCTL_NATIVE, &native, &native_sz, NULL, 0) < 0) {
    /* If sysctl failed, must be real ppc. */
    return (rosetta = -1);
  }
  return (rosetta = native ? -1 : 1);
}

#else  /* !ppc */

static int
check_rosetta(void)
{
  return -1;
}

#endif  /* !ppc */

int
main(int argc, char *argv[])
{
  int verbose = 0, ret = 0, i;
  void *func;
  char *progname = basename(argv[0]);
  void *handle = RTLD_NEXT;

  /* dlsym(RTLD_NEXT,...) under 10.5+ Rosetta doesn't handle this correctly. */
  if (check_rosetta() > 0 && __MPLS_TARGET_OSVER >= 1050) {
    handle = RTLD_DEFAULT;
  }

  if (argc > 1 && !strcmp(argv[1], "-v")) verbose = 1;

  for (i = 0; i < NUM_FUNCS; ++i) {
    func = dlsym(handle, func_names[i]);
    if (!func) {
      printf("  *** '_%s' not found\n", func_names[i]);
      ret = 1;
    } else if (verbose) {
      printf("  _%s = " PTR_FMT "\n", func_names[i], (ptrint_t) func);
    }
  }

  printf("%s %s.\n", progname, ret ? "failed" : "succeeded");
  return ret;
}
