/* 
  A version of malloc/free/realloc written by Doug Lea and released to the 
  public domain.  Send questions/comments/complaints/performance data
  to dl@cs.oswego.edu

  preliminary VERSION 2.6.2g Fri Dec 15 10:17:31 1995  Doug Lea  (dl at gee)

* Overview

  Vital statistics:

   Alignment:                            8-byte
   Assumed pointer representation:       4 bytes
   Assumed size_t  representation:       4 bytes
   Minimum wastage per allocated chunk:  4 bytes
   Maximum wastage per allocated chunk: 24 bytes 
   Minimum allocated size:              16 bytes (12 bytes usable, 4 overhead)
   Maximum allocated size:      2147483640 (2^31 - 8) bytes

   Explanations:

       Malloced chunks have space overhead of 4 bytes for the size
       field.  When a chunk is in use, only the `front' size is used,
       plus a bit in the NEXT adjacent chunk saying that its previous
       chunk is in use.

       When a chunk is freed, 12 additional bytes are needed; 4 for
       the trailing size field and 8 bytes for free list
       pointers. Thus, the minimum allocatable size is 16 bytes,
       of which 12 bytes are usable.

       It is assumed that 32 bits suffice to represent chunk sizes.
       The maximum size chunk is 2^31 - 8 bytes.  

       malloc(0) returns a pointer to something of the minimum
       allocatable size.  Requests for negative sizes (when size_t is
       signed) or those greater than (2^31 - 8) bytes will also return
       a minimum-sized chunk. 

       8 byte alignment is currently hardwired into the design.  This
       seems to suffice for all current machines and C compilers.
       Calling memalign will return a chunk that is both 8-byte
       aligned and meets the requested (power of two) alignment.

       Alignnment demands, plus the minimum allocatable size restriction
       make the worst-case wastage 24 bytes. This occurs only for
       a request of zero. The worst case for requests >= 16 bytes is 15
       bytes. (Empirically, average wastage is around 5 to 7 bytes.)


  Structure:

    This malloc, like any other, is a compromised design. 

    Chunks of memory are maintained using a `boundary tag' method as
    described in e.g., Knuth or Standish.  (See the paper by Paul
    Wilson ftp://ftp.cs.utexas.edu/pub/garbage/allocsrv.ps for a
    survey of such techniques.)  Sizes of free chunks are stored both
    in the front of each chunk and at the end.  This makes
    consolidating fragmented chunks into bigger chunks very fast.  The
    size fields also hold bits representing whether chunks are free or
    in use.

    Available chunks are kept in any of three places:

    * `av': An array of chunks serving as bin headers for consolidated
       chunks. Each bin is doubly linked.  The bins are approximately
       proportionally (log) spaced.  There are a lot of these bins
       (128). This may look excessive, but works very well in
       practice.  All procedures maintain the invariant that no
       consolidated chunk physically borders another one. 

    * `top': The top-most available chunk (i.e., the one bordering the
       end of available memory) is treated specially. It is never
       included in any bin, is always kept fully consolidated, is used
       only if no other chunk is available, and is released back to
       the system if it is very large (see TRIM_THRESHOLD).

    * `last_remainder': A bin holding only the remainder of the
       most recently split (non-top) chunk. This bin is checked
       before other non-fitting chunks, so as to provide better
       locality for runs of sequentially allocated chunks. 

    See below for further descriptions of these structures.


* Descriptions of public routines

  malloc:

    The requested size is first converted into a usable form, `nb'.
    This currently means to add 4 bytes overhead plus possibly more to
    obtain 8-byte alignment and/or to obtain a size of at least
    MINSIZE (currently 16 bytes), the smallest allocatable size.

    From there, there are five possible steps. (The first successful
    one is taken.)

      1. The bin corresponding to the request size is scanned, and if
          a chunk of exactly the right size is found, it is taken.
          (`Exactly' here means with a remainder of < 16 bytes.)

      2. The most recently remaindered chunk is used if it is
         big enough and any of the following hold:
           * It is exactly the right size
           * The remainder was created from a previous malloc call
             with a request of the same size as the current request size.
           * The request size is < 512 bytes (In other words, for this
             step, consecutive small requests are treated as if they 
             were all of the size.)

      3. Other bins are scanned in increasing size order, using a
         chunk big enough to fulfill the request, and splitting off any
         remainder.

      4. The chunk bordering the end of memory is split off.

      5. New space is obtained from the system using sbrk.  Memory is
         gathered from the system (in system page-sized units) in a
         way that allows chunks obtained across different sbrk calls
         to be consolidated, but does not require contiguous
         memory. Thus, it should be safe to intersperse mallocs with
         other sbrk calls.

  free: 

    There are three cases:

       1. free(0) has no effect.  

       2. If a returned chunk borders the current high end of memory,
          it is consolidated into the top, and if the total unused
          topmost memory exceeds the trim threshold, malloc_trim is
          called. The default value of the trim threshold is high enough
          so that trimming should only occur if the program is
          maintaining enough unused memory to be worth releasing.

       3. Other chunks are consolidated as they arrive, and
          placed in corresponding bins. (This includes the case of
          consolidating with the current `last_remainder').

  realloc:

    Reallocation proceeds in the usual way. If a chunk can be extended,
    it is, else a malloc-copy-free sequence is taken. 

    The old unix realloc convention of allowing the last-free'd chunk
    to be used as an argument to realloc is no longer supported.
    I don't know of any programs still relying on this feature,
    and allowing it would also allow too many other incorrect 
    usages of realloc to be sensible.

    Unless the #define REALLOC_ZERO_BYTES_FREES below is set,
    realloc with a size argument of zero (re)allocates a minimum-sized
    chunk. 

  memalign:

    memalign requests more than enough space from malloc, finds a spot
    within that chunk that meets the alignment request, and then
    possibly frees the leading and trailing space. Overreliance on
    memalign is a sure way to fragment space.

  valloc:

    valloc just invokes memalign with alignment argument equal
    to the page size of the system (or as near to this as can
    be figured out from all the includes/defines below.)

  calloc:

    calloc calls malloc, then zeroes out the allocated chunk.

  cfree:

    cfree just calls free.

  malloc_trim:

    This routine gives memory back to the system (via negative
    arguments to sbrk) if there is unused memory at the `high' end of
    the malloc pool. You can call this after freeing large blocks of
    memory to potentially reduce the system-level memory requirements
    of a program. However, it cannot guarantee to reduce memory. Under
    some allocation patterns, some large free blocks of memory will be
    locked between two used chunks, so they cannot be given back to
    the system.

    The `pad' argument to malloc_trim represents the amount of free
    trailing space to leave untrimmed. If this argument is zero,
    only the minimum amount of memory to maintain internal data
    structures will be left (one page or less). Non-zero arguments
    can be supplied to maintain enough trailing space to service
    future expected allocations without having to re-obtain memory
    from the system.

  malloc_usable_size:

    This routine tells you how many bytes you can actually use in
    an allocated chunk, which may be up to 24 bytes more than you
    requested (although typically much less; often 0). You can use
    this many bytes without worrying about overwriting other allocated
    objects. Not a particularly great programming practice, but still
    sometimes useful.

  malloc_stats:

    Prints on stderr the amount of space obtain from the system, the
    maximum amount (which may be more than current if malloc_trim got
    called), and the current number of bytes allocated via malloc (or
    realloc, etc) but not yet freed. (Note that this is the number of
    bytes allocated, not the number requested. It will be larger than
    the number requested because of overhead.)

  mallinfo:

    This version of malloc supports to the extent possible the
    standard SVID/XPG mallinfo routine that returns a struct
    containing the same kind of information you can get from
    malloc_stats. It is included mainly for use 
    on SVID/XPG compliant systems that have a /usr/include/malloc.h
    defining struct mallinfo. (If you'd like to install such
    a thing yourself, cut out the preliminary declarations as
    described below and save them in a malloc.h file. But there's
    no compelling reason to bother to do this.)

    mallinfo() returns (by-copy) a mallinfo struct.
    The SVID/XPG malloinfo struct contains a bunch of fields,
    most of which are not even meaningful in this version
    of malloc. They are left blank (zero). The fields that are
    meaningful are:

       int arena;    -- total space allocated from system 
       int ordblks;  -- number of available chunks 
       int uordblks; -- total allocated space 
       int fordblks; -- available (unallocated) space 

  mallopt:

    mallopt is the general SVID/XPG interface to tunable parameters.
    The format is to provide a (parameter-number, parameter-value) pair.
    mallopt then sets the corresponding parameter to the argument
    value if it can (i.e., so long as the value is meaningful),
    and returns 1 if successful else 0.

    To be compliant, several parameter numbers are predefined
    that have no effect on this malloc. However the following
    are supported:

    M_TRIM_THRESHOLD (parameter number -1) is 
      the maximum amount of unused trailing memory
      to keep before releasing via malloc_trim in free().

      Automatic trimming is mainly useful in long-lived programs.
      Because trimming can be slow, and can sometimes be wasteful (in
      cases where programs immediately afterward allocate more large
      chunks) the value should be high enough so that your overall
      system performance would improve by releasing.  As a rough
      guide, you might set to a value close to the average size of a
      process (program) running on your system.  Releasing this much
      memory would allow such a process to run in memory.

      The default value of 256K bytes appears to be a good
      compromise.  Must be greater than page size to have any useful
      effect.  To disable trimming completely, you can set to 
      (unsigned long)(-1);

    M_TOP_PAD (parameter number -2) is the amount of extra `padding' 
      space to allocate or retain whenever sbrk is called.
      It is used in two ways internally:

      * When sbrk is called to extend the top of the arena
        to satisfy a new malloc request, this much padding is
        added to the sbrk request.

      * When malloc_trim is called automatically from free(),
        it is used as the `pad' argument.

      In both cases, the actual amount of padding is rounded 
      so that the end of the arena is always a system page boundary.

      Default value is 4K bytes.

      The main reason for using padding is to avoid calling sbrk so
      often. Having even a small pad greatly reduces the likelihood
      that nearly every malloc request during program start-up (or
      after trimming) will invoke sbrk. In systems where sbrk is
      relatively slow, it can pay to increase this value. Setting it
      to 0 reduces best-case (but not necessarily typical case) memory
      usage to a dead minimum.



* Debugging:

    Because freed chunks may be overwritten with link fields, this
    malloc will often die when freed memory is overwritten by user
    programs.  This can be very effective (albeit in an annoying way)
    in helping users track down dangling pointers.

    If you compile with -DDEBUG, a number of assertion checks are
    enabled that will catch more memory errors. You probably won't be
    able to make much sense of the actual assertion errors, but they
    should help you locate incorrectly overwritten memory.  The
    checking is fairly extensive, and will slow down execution
    noticeably. Calling malloc_stats or mallinfo with DEBUG set will
    attempt to check every allocated and free chunk in the course of
    computing the summmaries.

    Setting DEBUG may also be helpful if you are trying to modify 
    this code. The assertions in the check routines spell out in more 
    detail the assumptions and invariants underlying the code.

* Performance differences from previous versions

    Users of malloc-2.5.X will find that generally, the current
    version conserves space better, especially when large chunks are
    allocated. For example, it wastes much less memory when user
    programs occasionally do things like like allocate space for GIF
    images amid other requests.  Since the current version does not
    delay consolidation, it is usually faster for mixtures including
    large chunks, but is (only) sometimes slower when lots of uniform
    small ones are allocated. For example, the `cfrac' program (see
    http://www.cs.colorado.edu/~grunwald) runs 2-6% slower (for
    various test inputs), but uses up to 22% less memory than version
    2.5.3 on a Sparc-10.

    Version 2.6.2 has almost identical space characteristics as 2.6.1,
    but is normally faster.

* Concurrency

    This malloc is NOT designed to work in multithreaded applications.
    No semaphores or other concurrency control are provided to ensure
    that multiple malloc or free calls don't run at the same time, which
    could be disasterous. A single semaphore could be used across malloc,
    realloc, and free. It would be hard to obtain finer granularity.


* Implementation notes

    (The following includes lightly edited explanations by Colin Plumb.)

    An allocated chunk looks like the following.  "chunk" is the front of
    the chunk for the purpose of most of the malloc code, but "mem" is the
    pointer that is returned to the user.  "Nextchunk" is the beginning
    of the next contiguous chunk.


    chunk-> +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             Size of chunk, in bytes                         |P|
      mem-> +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             User data starts here...                          .
            .                                                               .
            .             (malloc_usable_space() bytes)                     .
            .                                                               |
nextchunk-> +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             Size of next chunk                              |1|
            +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

    Chunks always begin on odd-word boundries, so the mem portion
    (which is returned to the user) is on an even word boundary, and
    thus double-word aligned.

    Free chunks are stored in circular doubly-linked lists, and look like this:

    chunk-> +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             Size of chunk, in bytes                         |P|
      mem-> +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             Forward pointer to next chunk in list             |
            +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             Back pointer to previous chunk in list            |
            +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             Unused space (may be 0 bytes long)                .
            .                                                               .
            .                                                               |
            +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             Size of chunk, in bytes                           |
nextchunk-> +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
            |             Size of next chunk                              |0|
            +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

    The P (PREV_INUSE) bit, stored in the unused low-order bit of the
    chunk size (which is always a multiple of two words), is an in-use
    bit for the *previous* chunk.  If that bit is *clear*, then the
    word before the current chunk size contains the previous chunk
    size, and can be used to find the front of the previous chunk.
    (The very first chunk allocated always has this
    previous-in-use-bit set, preventing access to non-existent (or
    non-owned) memory.)

    The only exception to all this is the special chunk `top', which
    doesn't bother using the trailing size field since there is no
    next contiguous chunk that would have to index off it. (After
    initialization, `top' is forced to always exist.  If it would
    become less than MINSIZE bytes long, it is replenished via sbrk.)

    The bins, `av_' are an array of fd/bk pointers serving as the
    heads of (initially empty) doubly-linked lists of chunks.  The
    chunks in each bin are linked in decreasing sorted order by size.
    This is irrelevant for the small bins, which all contain the
    same-sized chunks, but facilitates best-fit allocation for larger
    chunks.  Chunks of the same size are linked with the most recently
    freed at the front, and allocations are taken from the back.  This
    results in LRU or FIFO allocation order, which tends to give each
    chunk an equal opportunity to be consolidated with adjacent freed
    chunks, resulting in larger free chunks and less fragmentation.

    The special chunks `top' and `last_remainder' get their own bins,
    although `top' is never properly linked to its bin since it is
    always handled specially.

    Search is generally via best-fit; i.e., the smallest (with ties
    going to approximately the least recently used) chunk that fits is
    selected.  The use of `top' is in accord with this rule.  In
    effect, `top' is treated as larger (and thus less well fitting)
    than any other available chunk since it can be extended to be as
    large as necessary (up to system limitations).

    The exception to this search rule is that in the absense of exact
    fits, runs of same-sized (or merely `small') requests use the
    remainder of the chunk used for the previous such request. This
    tends to give contiguous chunks coextensive lifetimes, which
    improves locality and often reduces fragmentation.

    All allocations are made from the the `lowest' part of any found
    chunk. (The implementation invariant is that prev_inuse is always
    true of any allocated chunk; i.e., that each allocated chunk
    borders a previously allocated and still in-use chunk.) This also
    tends to reduce fragmentation, improve locality, and increase the
    likelihood that malloc_trim will actually release memory.

    A one-level index structure is placed on top of the bins.  (This
    helps compensate for large numbers of bins.)  `binblocks' is a
    one-word bitvector recording whether groups of BINBLOCKWIDTH bins
    have any (possibly) non-empty bins, so they can be skipped over all
    at once during during traversals. The bits are NOT always cleared
    as soon as all bins in a block are empty, but instead only when all
    are noticed to be empty during traversal in malloc.

  * Style

    The implementation is in straight, hand-tuned ANSI C.  Among other
    consequences, it uses a lot of macros. These would be nicer as
    inlinable procedures, but using macros allows use with
    non-inlining compilers.  The use of macros etc., requires that, to
    be at all usable, this code be compiled using an optimizing
    compiler (for example gcc -O2) that can simplify expressions and
    control paths.  Also, because there are so many different twisty
    paths through malloc steps, the code is not exactly elegant.



* History:

    Based loosely on libg++-1.2X malloc. (It retains some of the overall 
       structure of old version,  but most details differ.)

    Trial version Fri Aug 28 13:14:29 1992  Doug Lea  (dl at g.oswego.edu)

    V2.5 Sat Aug  7 07:41:59 1993  Doug Lea  (dl at g.oswego.edu)
      * removed potential for odd address access in prev_chunk
      * removed dependency on getpagesize.h
      * misc cosmetics and a bit more internal documentation
      * anticosmetics: mangled names in macros to evade debugger strangeness
      * tested on sparc, hp-700, dec-mips, rs6000 
          with gcc & native cc (hp, dec only) allowing
          Detlefs & Zorn comparison study (to appear, SIGPLAN Notices.)

    V2.5.1 Sat Aug 14 15:40:43 1993  Doug Lea  (dl at g)
      * faster bin computation & slightly different binning
      * merged all consolidations to one part of malloc proper
         (eliminating old malloc_find_space & malloc_clean_bin)
      * Scan 2 returns chunks (not just 1)

     Sat Apr  2 06:51:25 1994  Doug Lea  (dl at g)
      * Propagate failure in realloc if malloc returns 0
      * Add stuff to allow compilation on non-ANSI compilers 
          from kpv@research.att.com
     
    V2.5.2 Tue Apr  5 16:20:40 1994  Doug Lea  (dl at g)
      * realloc: try to expand in both directions
      * malloc: swap order of clean-bin strategy;
      * realloc: only conditionally expand backwards
      * Try not to scavenge used bins
      * Use bin counts as a guide to preallocation
      * Occasionally bin return list chunks in first scan
      * Add a few optimizations from colin@nyx10.cs.du.edu

    V2.5.3 Tue Apr 26 10:16:01 1994  Doug Lea  (dl at g)

    V2.5.4 Wed Nov  1 07:54:51 1995  Doug Lea  (dl at gee)
      * Added malloc_trim, with help from Wolfram Gloger 
        (wmglo@Dent.MED.Uni-Muenchen.DE).

    V2.6.0 Sat Nov  4 07:05:23 1995  Doug Lea  (dl at gee)
      * Removed footers when chunks are in use. Thanks to
        Paul Wilson (wilson@cs.texas.edu) for the suggestion.

    V2.6.1 Sat Dec  2 14:10:57 1995  Doug Lea  (dl at gee)
      * Re-tuned and fixed to behave more nicely with above two changes.
      * Removed all preallocation code since under current scheme
        the work required to undo bad preallocations exceeds
        the work saved in good cases for most test programs.
      * No longer use return list or unconsolidated bins since
        no scheme using them consistently outperforms those that don't
        given above changes.
      * Use best fit for very large chunks to prevent some worst-cases.
      * Added some support for debugging

    V2.6.2 Tue Dec  5 06:52:55 1995  Doug Lea  (dl at gee)
      * Better tracking of last_remainder
      * Pack bins using idea from  colin@nyx10.cs.du.edu
      * Use ordered bins instead of best-fit threshhold
      * Eliminate block-local decls to simplify tracing and debugging.
      * Support another case of realloc via move into top
      * Fix error occuring when initial sbrk_base not word-aligned.  
      * Rely on page size for units instead of SBRK_UNIT to
        avoid surprises about sbrk alignment conventions.
      * Add mallinfo, mallopt. Thanks to Raymond Nijssen
         (raymond@es.ele.tue.nl) for the suggestion. 
      * Add `pad' argument to malloc_trim and top_pad mallopt parameter.
      * More precautions for cases where other routines call sbrk,
         courtesy of Wolfram Gloger (Gloger@lrz.uni-muenchen.de).

*/



/* ---------- To make a malloc.h, start cutting here ------------ */

/* preliminaries */

#ifndef __STD_C
#ifdef __STDC__
#define __STD_C     1
#else
#if __cplusplus
#define __STD_C     1
#else
#define __STD_C     0
#endif /*__cplusplus*/
#endif /*__STDC__*/
#endif /*__STD_C*/

#ifndef Void_t
#if __STD_C
#define Void_t      void
#else
#define Void_t      char
#endif
#endif /*Void_t*/

#if __STD_C
#include <stddef.h>   /* for size_t */
#else
#include <sys/types.h>
#endif

#include <stdio.h>    /* needed for malloc_stats */

#if DEBUG             /* define DEBUG to get run-time debug assertions */
#include <assert.h>
#else
#define assert(x) ((void)0)
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __linux__

#if __STD_C

Void_t * __default_morecore_init (ptrdiff_t);
Void_t *(*__morecore)(ptrdiff_t) = __default_morecore_init;

#else

Void_t * __default_morecore_init ();
Void_t *(*__morecore)() = __default_morecore_init;

#endif

#define MORECORE (*__morecore)
#define MORECORE_FAILURE 0

#else /* __linux__ */

#if __STD_C
extern Void_t*     sbrk(ptrdiff_t);
#else
extern Void_t*     sbrk();
#endif

#define MORECORE sbrk
#define MORECORE_FAILURE -1

#endif /* __linux__ */

#if defined(__linux__) && defined(__ELF__)

#define CALLOC		__libc_calloc
#define FREE		__libc_free
#define MALLOC		__libc_malloc
#define MEMALIGN	__libc_memalign
#define REALLOC		__libc_realloc
#define VALLOC		__libc_valloc

#pragma weak calloc = __libc_calloc
#pragma weak free = __libc_free
#pragma weak cfree = __libc_free
#pragma weak malloc = __libc_malloc
#pragma weak memalign = __libc_memalign
#pragma weak realloc = __libc_realloc
#pragma weak valloc = __libc_valloc

#else

#define CALLOC		calloc
#define FREE		free
#define MALLOC		malloc
#define MEMALIGN	memalign
#define REALLOC		realloc
#define VALLOC		valloc

#endif

/* Declarations of public routines */

#if __STD_C
Void_t* MALLOC(size_t);
void    FREE(Void_t*);
Void_t* REALLOC(Void_t*, size_t);
Void_t* MEMALIGN(size_t, size_t);
Void_t* VALLOC(size_t);
Void_t* CALLOC(size_t, size_t);
void    cfree(Void_t*);
int     malloc_trim(size_t);
size_t  malloc_usable_size(Void_t*);
void    malloc_stats();
int     mallopt(int, int);
struct mallinfo mallinfo(void);
#else
Void_t* MALLOC();
void    FREE();
Void_t* REALLOC();
Void_t* MEMALIGN();
Void_t* VALLOC();
Void_t* CALLOC();
void    cfree();
int     malloc_trim();
size_t  malloc_usable_size();
void    malloc_stats();
int     mallopt();
struct mallinfo mallinfo();
#endif


/*
  Compile-time options
*/

/*
  REALLOC_ZERO_BYTES_FREES should be set if a call to
  realloc with zero bytes should be the same as a call to free.
  Some people think it should. Otherwise, since this malloc
  returns a unique pointer for malloc(0), so does realloc(p, 0). 
*/


/*   #define REALLOC_ZERO_BYTES_FREES */


/*
  HAVE_MEMCPY should be defined if you are not otherwise using
  ANSI STD C, but still have memcpy and memset in your C library
  and want to use them. By default defined.
*/

#define HAVE_MEMCPY 

/* how to zero out and copy memory (needed in calloc, realloc) */

#if __STD_C || defined(HAVE_MEMCPY)

void* memset(void*, int, size_t);
void* memcpy(void*, const void*, size_t);

#define MALLOC_ZERO(charp, nbytes)  memset(charp, 0, nbytes)
#define MALLOC_COPY(dest,src,nbytes) memcpy((dest), (src), (nbytes))

#else

/* We only invoke with multiples of size_t units, with size_t alignment */

#define MALLOC_ZERO(charp, nbytes)                                            \
{                                                                             \
  size_t* mzp = (size_t*)(charp);                                             \
  size_t mzn = (nbytes) / sizeof(size_t);                                     \
  while (mzn-- > 0) *mzp++ = 0;                                               \
} 

#define MALLOC_COPY(dest,src,nbytes)                                          \
{                                                                             \
  size_t* mcsrc = (size_t*) src;                                              \
  size_t* mcdst = (size_t*) dest;                                             \
  long mcn = (nbytes) / sizeof(size_t);                                       \
  while (mcn-- > 0) *mcdst++ = *mcsrc++;                                      \
}

#endif


/*

  HAVE_USR_INCLUDE_MALLOC_H should be set if you have a
  /usr/include/malloc.h file that includes an SVID2/XPG2 declaration
  of struct mallinfo.  If so, it is included; else an SVID2/XPG2
  compliant version is declared within this file. Since these must be
  precisely the same for mallinfo and mallopt to work anyway, the main
  reason to define this would be to prevent multiple-declaration
  errors in files already including malloc.h.

*/

/* #define HAVE_USR_INCLUDE_MALLOC_H */

#if HAVE_USR_INCLUDE_MALLOC_H
#include "/usr/include/malloc.h"
#else

/* SVID2/XPG mallinfo structure */

struct mallinfo {
  int arena;    /* total space allocated from system */
  int ordblks;  /* number of available chunks */
  int smblks;   /* unused -- always zero */
  int hblks;    /* unused -- always zero */
  int hblkhd;   /* unused -- always zero */
  int usmblks;  /* unused -- always zero */
  int fsmblks;  /* unused -- always zero */
  int uordblks; /* total allocated space */
  int fordblks; /* available (unallocated) space */
  int keepcost; /* unused -- always zero */
};	

/* SVID2/XPG mallopt options */
#define M_MXFAST  1
#define M_NLBLKS  2
#define M_GRAIN   3
#define M_KEEP    4

#endif

/* mallopt options that actually do something */

#define M_TRIM_THRESHOLD  -1
#define M_TOP_PAD         -2

/* 
  Initial values of tunable parameters 
*/

#ifndef DEFAULT_TRIM_THRESHOLD
#define DEFAULT_TRIM_THRESHOLD (256 * 1024)
#endif


#ifndef DEFAULT_TOP_PAD
#define DEFAULT_TOP_PAD        (4 * 1024)
#endif

/* mechanics for getpagesize; adapted from bsd/gnu getpagesize.h */

#if defined(BSD) || defined(DGUX) || defined(HAVE_GETPAGESIZE)
   extern size_t getpagesize();
#  define malloc_getpagesize getpagesize()
#else
#  include <sys/param.h>
#  ifdef EXEC_PAGESIZE
#    define malloc_getpagesize EXEC_PAGESIZE
#  else
#    ifdef NBPG
#      ifndef CLSIZE
#        define malloc_getpagesize NBPG
#      else
#        define malloc_getpagesize (NBPG * CLSIZE)
#      endif
#    else 
#      ifdef NBPC
#        define malloc_getpagesize NBPC
#      else
#        ifdef PAGESIZE
#          define malloc_getpagesize PAGESIZE
#        else
#          define malloc_getpagesize (8192) /* just guess */
#        endif
#      endif
#    endif 
#  endif
#endif 



#ifdef __cplusplus
};  /* end of extern "C" */
#endif

/* ---------- To make a malloc.h, end cutting here ------------ */


/*  CHUNKS */


struct malloc_chunk
{
  size_t size;               /* Size in bytes, including overhead. */
  struct malloc_chunk* fd;   /* double links -- used only if free. */
  struct malloc_chunk* bk;
  size_t unused;             /* to pad decl to min chunk size */
};

/* size field is or'ed with PREV_INUSE when previous adjacent chunk in use*/

#define PREV_INUSE 0x1 


typedef struct malloc_chunk* mchunkptr;

/*  sizes, alignments */

#define SIZE_SZ                (sizeof(size_t))
#define MALLOC_ALIGN_MASK      (SIZE_SZ + SIZE_SZ - 1)
#define MINSIZE                (sizeof(struct malloc_chunk))

/* pad request bytes into a usable size */

#define request2size(req) \
  (((long)(req) < (long)(MINSIZE - SIZE_SZ)) ?  MINSIZE : \
   (((req) + SIZE_SZ + MALLOC_ALIGN_MASK) & ~(MALLOC_ALIGN_MASK)))


/* Check if m has acceptable alignment */

#define aligned_OK(m)    (((size_t)((m)) & (MALLOC_ALIGN_MASK)) == 0)




/* 
  Physical chunk operations  
*/

/* Ptr to next physical malloc_chunk. */

#define next_chunk(p) ((mchunkptr)( ((char*)(p)) + ((p)->size & ~PREV_INUSE) ))

/* Ptr to previous physical malloc_chunk */

#define prev_chunk(p)\
   ((mchunkptr)( ((char*)(p)) - *((size_t*)((char*)(p) - SIZE_SZ))))


/* Treat space at ptr + offset as a chunk */

#define chunk_at_offset(p, s)  ((mchunkptr)(((char*)(p)) + (s)))

/* conversion from malloc headers to user pointers, and back */

#define chunk2mem(p)   ((Void_t*)((char*)(p) + SIZE_SZ))
#define mem2chunk(mem) ((mchunkptr)((char*)(mem) - SIZE_SZ))



/* 
  Dealing with use bits 
*/

/* extract p's inuse bit */

#define inuse(p)\
((((mchunkptr)(((char*)(p))+((p)->size & ~PREV_INUSE)))->size) & PREV_INUSE)

/* extract inuse bit of previous chunk */

#define prev_inuse(p)  ((p)->size & PREV_INUSE)

/* set/clear chunk as in use without otherwise disturbing */

#define set_inuse(p)\
((mchunkptr)(((char*)(p)) + ((p)->size & ~PREV_INUSE)))->size |= PREV_INUSE

#define clear_inuse(p)\
((mchunkptr)(((char*)(p)) + ((p)->size & ~PREV_INUSE)))->size &= ~(PREV_INUSE)

/* check/set/clear inuse bits in known places */

#define inuse_bit_at_offset(p, s)\
 (((mchunkptr)(((char*)(p)) + (s)))->size & PREV_INUSE)

#define set_inuse_bit_at_offset(p, s)\
 (((mchunkptr)(((char*)(p)) + (s)))->size |= PREV_INUSE)

#define clear_inuse_bit_at_offset(p, s)\
 (((mchunkptr)(((char*)(p)) + (s)))->size &= ~(PREV_INUSE))






/* 
  Dealing with size fields 
*/

/* Get size, ignoring use bits */

#define chunksize(p)          ((p)->size & ~PREV_INUSE)

/* Set size at head, without disturbing its use bit */

#define set_head_size(p, s)   ((p)->size = (((p)->size & PREV_INUSE) | (s)))

/* Set size/use ignoring previous bits in header */

#define set_head(p, s)        ((p)->size = (s))

/* Set size at footer (only when chunk is not in use) */

#define set_foot_size(p, s)   (*((size_t*)((char*)(p) + (s) - SIZE_SZ)) = (s))

/* Get size of previous (but not inuse) chunk */

#define prev_size(p)          (*((size_t*)((char*)(p) - SIZE_SZ)))




/*
   BINS and related static data
*/

/* 
   The bins are just an array of list headers, arranged in
   a way so that they can always be coerced into malloc_chunks
   (so long as the size fields aren't ever accessed).
*/

typedef struct malloc_chunk* mbinptr;

#define bin_at(i)      ((mbinptr)(&(av_[2 * (i)])))
#define next_bin(b)    ((mbinptr)((char*)(b) + 2 * sizeof(mbinptr)))

#define NAV             128   /* number of bins */
#define BINBLOCKWIDTH     4   /* bins per block */

/*
   The first 2 bins are never indexed. The corresponding av_ cells are instead
   used for bookkeeping. This is not to save space, but to simplify
   indexing, maintain locality, and avoid some initialization tests.
*/


#define binblocks      (bin_at(0)->size) /* bitvector of nonempty blocks */

#define top            (bin_at(0)->fd)   /* The topmost chunk */

/*
   Because top initially points to its own bin with initially
   zero size, thus forcing extension on the first malloc request, 
   we avoid having any special code in malloc to check whether 
   it even exists yet. But we still need to in malloc_extend_top.
*/

#define initial_top    ((mchunkptr)(av_)) 


#define last_remainder (bin_at(1))       /* remainder from last split */
/* (Even though overlaps with bin_at(0), size field of bin_at(1) is usable) */


/* Helper macro to initialize bins */

#define IAV(i)  (mbinptr)(av_ + 2 * i), (mbinptr)(av_ + 2 * i)

static mbinptr av_[NAV * 2 + 2] = {
       0, 
  IAV(0),   IAV(1),   IAV(2),   IAV(3),   IAV(4), 
  IAV(5),   IAV(6),   IAV(7),   IAV(8),   IAV(9),
  IAV(10),  IAV(11),  IAV(12),  IAV(13),  IAV(14), 
  IAV(15),  IAV(16),  IAV(17),  IAV(18),  IAV(19),
  IAV(20),  IAV(21),  IAV(22),  IAV(23),  IAV(24), 
  IAV(25),  IAV(26),  IAV(27),  IAV(28),  IAV(29),
  IAV(30),  IAV(31),  IAV(32),  IAV(33),  IAV(34), 
  IAV(35),  IAV(36),  IAV(37),  IAV(38),  IAV(39),
  IAV(40),  IAV(41),  IAV(42),  IAV(43),  IAV(44), 
  IAV(45),  IAV(46),  IAV(47),  IAV(48),  IAV(49),
  IAV(50),  IAV(51),  IAV(52),  IAV(53),  IAV(54), 
  IAV(55),  IAV(56),  IAV(57),  IAV(58),  IAV(59),
  IAV(60),  IAV(61),  IAV(62),  IAV(63),  IAV(64), 
  IAV(65),  IAV(66),  IAV(67),  IAV(68),  IAV(69),
  IAV(70),  IAV(71),  IAV(72),  IAV(73),  IAV(74), 
  IAV(75),  IAV(76),  IAV(77),  IAV(78),  IAV(79),
  IAV(80),  IAV(81),  IAV(82),  IAV(83),  IAV(84), 
  IAV(85),  IAV(86),  IAV(87),  IAV(88),  IAV(89),
  IAV(90),  IAV(91),  IAV(92),  IAV(93),  IAV(94), 
  IAV(95),  IAV(96),  IAV(97),  IAV(98),  IAV(99),
  IAV(100), IAV(101), IAV(102), IAV(103), IAV(104), 
  IAV(105), IAV(106), IAV(107), IAV(108), IAV(109),
  IAV(110), IAV(111), IAV(112), IAV(113), IAV(114), 
  IAV(115), IAV(116), IAV(117), IAV(118), IAV(119),
  IAV(120), IAV(121), IAV(122), IAV(123), IAV(124), 
  IAV(125), IAV(126), IAV(127), 0
};


/* Other static bookkeeping data */

static unsigned long trim_threshold = DEFAULT_TRIM_THRESHOLD;
static unsigned long top_pad = DEFAULT_TOP_PAD;

/* internal working copy of mallinfo */
static struct mallinfo current_mallinfo = {  0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* The total memory obtained from system via sbrk */
#define sbrked_mem  (current_mallinfo.arena)

/* The maximum memory obtained from system via sbrk */
static size_t max_sbrked_mem = 0; 

/* The first value returned from sbrk */
static char* sbrk_base = (char*)(-1);



/* 
  Operations on bins and bin lists
*/


/* 
  Indexing into bins

  Bins are log-spaced:

  64 bins of size       8
  32 bins of size      64
  16 bins of size     512
   8 bins of size    4096
   4 bins of size   32768
   2 bins of size  262144
   1 bin  of size what's left

  There is actually a little bit of slop in the numbers in bin_index
  for the sake of speed. This makes no difference elsewhere.
*/

#define bin_index(sz)                                                          \
(((((unsigned long)(sz)) >> 9) ==    0) ?       (((unsigned long)(sz)) >>  3): \
 ((((unsigned long)(sz)) >> 9) <=    4) ?  56 + (((unsigned long)(sz)) >>  6): \
 ((((unsigned long)(sz)) >> 9) <=   20) ?  91 + (((unsigned long)(sz)) >>  9): \
 ((((unsigned long)(sz)) >> 9) <=   84) ? 110 + (((unsigned long)(sz)) >> 12): \
 ((((unsigned long)(sz)) >> 9) <=  340) ? 119 + (((unsigned long)(sz)) >> 15): \
 ((((unsigned long)(sz)) >> 9) <= 1364) ? 124 + (((unsigned long)(sz)) >> 18): \
                                          126)                     
/* 
  bins for chunks < 512 are all spaced 8 bytes apart, and hold
  identically sized chunks. This is exploited in malloc.
*/

#define MAX_SMALLBIN         63
#define MAX_SMALLBIN_SIZE   512
#define SMALLBIN_WIDTH        8

#define smallbin_index(sz)  (((unsigned long)(sz)) >> 3)


/* 
   Requests are `small' if both the corresponding and the next bin are small
*/

#define is_small_request(nb) (nb < MAX_SMALLBIN_SIZE - SMALLBIN_WIDTH)



/* field-extraction macros */

#define first(b) ((b)->fd)
#define last(b)  ((b)->bk)


/* bin<->block macros */

#define idx2binblock(ix)    (1 << (ix / BINBLOCKWIDTH))
#define mark_binblock(ii)   (binblocks |= idx2binblock(ii))
#define clear_binblock(ii)  (binblocks &= ~(idx2binblock(ii)))


/*  
  Linking macros.
  Call these only with variables, not arbitrary expressions, as arguments 
*/

/* 
  Place chunk p of size s in its bin, in size order,
  putting it ahead of others of same size 
*/

#define frontlink(P, S, IDX, BK, FD)                                          \
{                                                                             \
  IDX = bin_index(S);                                                         \
  mark_binblock(IDX);                                                         \
  BK = bin_at(IDX);                                                           \
  FD = BK->fd;                                                                \
  if (FD != BK  && IDX > MAX_SMALLBIN)                                        \
  {                                                                           \
    while (FD != BK && S < chunksize(FD))                                     \
    {                                                                         \
      FD = FD->fd;                                                            \
    }                                                                         \
    BK = FD->bk;                                                              \
  }                                                                           \
  P->bk = BK;                                                                 \
  P->fd = FD;                                                                 \
  FD->bk = BK->fd = P;                                                        \
}

/* Simplified version for known small chunks */

#define smallfrontlink(P, S, IDX, BK, FD)                                     \
{                                                                             \
  IDX = smallbin_index(S);                                                    \
  mark_binblock(IDX);                                                         \
  BK = bin_at(IDX);                                                           \
  FD = BK->fd;                                                                \
  P->bk = BK;                                                                 \
  P->fd = FD;                                                                 \
  FD->bk = BK->fd = P;                                                        \
}



/* Same, except start at back instead of front -- used for known old chunks */

#define backlink(P, S, IDX, BK, FD)                                           \
{                                                                             \
  IDX = bin_index(S);                                                         \
  mark_binblock(IDX);                                                         \
  FD = bin_at(IDX);                                                           \
  BK = FD->bk;                                                                \
  if (FD != BK  && IDX > MAX_SMALLBIN)                                        \
  {                                                                           \
    while (FD != BK && S > chunksize(BK))                                     \
    {                                                                         \
      BK = BK->bk;                                                            \
    }                                                                         \
    FD = BK->fd;                                                              \
  }                                                                           \
  P->bk = BK;                                                                 \
  P->fd = FD;                                                                 \
  FD->bk = BK->fd = P;                                                        \
}

/* take a chunk off a list */

#define unlink(P, BK, FD)                                                     \
{                                                                             \
  BK = P->bk;                                                                 \
  FD = P->fd;                                                                 \
  FD->bk = BK;  BK->fd = FD;                                                  \
}                                                                             \

/* Place p as the last remainder */

#define link_remainder(P)                                                     \
{                                                                             \
  P->fd = P->bk = last_remainder;                                             \
  last_remainder->fd = last_remainder->bk =   P;                              \
}

/* Clear the last_remainder bin */

#define clear_remainder                                                       \
{                                                                             \
  last_remainder->fd = last_remainder->bk = last_remainder;                   \
}



/* 
  Debugging support 
*/

#if DEBUG


/*
  These routines make a number of assertions about the states
  of data structures that should be true at all times. If any
  are not true, it's very likely that a user program has somehow
  trashed memory. (It's also possible that there is a coding error
  in malloc. In which case, please report it!)
*/

#if __STD_C
static void do_check_chunk(mchunkptr p) 
#else
static void do_check_chunk(p) mchunkptr p;
#endif
{ 
  size_t sz = p->size & ~PREV_INUSE;

  /* Check for legal address ... */
  assert((char*)p >= sbrk_base);
  if (p != top) 
    assert((char*)p + sz <= (char*)top);
  else
    assert((char*)p + sz <= sbrk_base + sbrked_mem);
}


#if __STD_C
static void do_check_free_chunk(mchunkptr p) 
#else
static void do_check_free_chunk(p) mchunkptr p;
#endif
{ 
  size_t sz = p->size & ~PREV_INUSE;
  mchunkptr next = chunk_at_offset(p, sz);

  do_check_chunk(p);

  /* Check whether it claims to be free ... */
  assert(!inuse(p));

  /* Unless a special marker, must have OK fields */
  if ((long)sz >= (long)MINSIZE)
  {
    assert((sz & MALLOC_ALIGN_MASK) == 0);
    assert((((size_t)((char*)(p) + SIZE_SZ)) & MALLOC_ALIGN_MASK) == 0);
    /* ... matching footer field */
    assert(*((size_t*)((char*)(p) + sz - SIZE_SZ)) == sz);
    /* ... and is fully consolidated */
    assert(prev_inuse(p));
    assert (next == top || inuse(next));
    
    /* ... and has minimally sane links */
    assert(p->fd->bk == p);
    assert(p->bk->fd == p);
  }
}

#if __STD_C
static void do_check_inuse_chunk(mchunkptr p) 
#else
static void do_check_inuse_chunk(p) mchunkptr p;
#endif
{ 
  mchunkptr next = next_chunk(p);
  do_check_chunk(p);

  /* Check whether it claims to be in use ... */
  assert(inuse(p));

  /* ... and is surrounded by OK chunks.
         Since more things can be checked with free chunks than inuse ones,
         if an inuse chunk borders them and debug is on, it's worth doing them.
  */
  if (!prev_inuse(p)) 
  {
    mchunkptr prv = prev_chunk(p);
    assert(next_chunk(prv) == p);
    do_check_free_chunk(prv);
  }
  if (next == top)
    assert(prev_inuse(next));
  else if (!inuse(next))
    do_check_free_chunk(next);

}

#if __STD_C
static void do_check_malloced_chunk(mchunkptr p, size_t s) 
#else
static void do_check_malloced_chunk(p, s) mchunkptr p; size_t s;
#endif
{
  size_t sz = p->size & ~PREV_INUSE;
  long room = sz - s;

  do_check_inuse_chunk(p);

  /* Legal size ... */
  assert((long)sz >= (long)MINSIZE);
  assert((sz & MALLOC_ALIGN_MASK) == 0);
  assert(room >= 0);
  assert(room < (long)MINSIZE);

  /* ... and alignment */
  assert((((size_t)((char*)(p) + SIZE_SZ)) & MALLOC_ALIGN_MASK) == 0);

  /* ... and was allocated at front of an available chunk */
  assert(prev_inuse(p));
}


#define check_free_chunk(P)  do_check_free_chunk(P)
#define check_inuse_chunk(P) do_check_inuse_chunk(P)
#define check_chunk(P) do_check_chunk(P)
#define check_malloced_chunk(P,N) do_check_malloced_chunk(P,N)
#else
#define check_free_chunk(P) 
#define check_inuse_chunk(P)
#define check_chunk(P)
#define check_malloced_chunk(P,N)
#endif



#if __STD_C
static Void_t* malloc_extend_top(size_t nb)
#else
static Void_t* malloc_extend_top(nb) size_t nb;
#endif
{
  char*     brk;                 /* return value from sbrk */
  size_t    front_misalign;      /* unusable bytes at front of sbrked space */
  size_t    correction;          /* bytes for 2nd sbrk call */
  char*     new_brk;             /* return of 2nd sbrk call */
  size_t    top_size;            /* new size of top chunk */

  mchunkptr old_top = top;       /* Record state of old top */
  size_t    old_top_size = chunksize(old_top);
  char*     old_end = (char*)(chunk_at_offset(old_top, old_top_size));

  /* Pad request with top_pad plus minimal overhead */
  
  size_t sbrk_size = nb + top_pad + MINSIZE;
  unsigned long pagesz = malloc_getpagesize;

  /* if not the first time through, round to preserve page boundary */
  /* (Otherwise, we need to correct to a page size below anyway.) */
  /* (We also correct below if an intervening foreign sbrk call.) */

  if (sbrk_base != (char*)(-1))
    sbrk_size = ((sbrk_size + (pagesz -1)) / pagesz) * pagesz;

  brk = (char*)(MORECORE (sbrk_size));

  /* Return 0 if sbrk failed or if a foreign sbrk call killed our space */
  if (brk == (char*)(MORECORE_FAILURE) || (brk < old_end && old_top != initial_top))
    return 0;     

  sbrked_mem += sbrk_size;

  if (brk == old_end) /* can just add bytes to current top */
  {
    top_size = sbrk_size + chunksize(top);
    set_head(top, top_size | PREV_INUSE);
  }
  else
  {
    if (sbrk_base == (char*)(-1))  /* First time through. Record base */
      sbrk_base = brk;
    else  /* Someone else called sbrk().  Count those bytes as sbrked_mem. */
      sbrked_mem += brk - (char*)old_end;

    /* Guarantee alignment of first new chunk made from this space */
    front_misalign = (size_t)chunk2mem(brk) & MALLOC_ALIGN_MASK;
    if (front_misalign > 0) 
    {
      correction = (MALLOC_ALIGN_MASK + 1) - front_misalign;
      brk += correction;
    }
    else
      correction = 0;

    /* Guarantee the next brk will be at a page boundary */
    correction += pagesz - ((size_t)(brk + sbrk_size) & (pagesz - 1));

    /* Allocate correction */
    new_brk = (char*)(MORECORE (correction));
    if (new_brk == (char*)(MORECORE_FAILURE)) return 0; 

    sbrked_mem += correction;

    top = (mchunkptr)brk;
    top_size = new_brk - brk + correction;
    set_head(top, top_size | PREV_INUSE);

    if (old_top != initial_top)
    {
      /* There must have been an intervening foreign sbrk call. */
      /* A double fencepost is necessary to prevent consolidation */
      chunk_at_offset(old_top, old_top_size - 2*SIZE_SZ)->size = 
        SIZE_SZ|PREV_INUSE;
      chunk_at_offset(old_top, old_top_size -   SIZE_SZ)->size = 
        SIZE_SZ|PREV_INUSE;
      
      /* Release the rest of it via free. */
      set_head_size(old_top, old_top_size - 2 * SIZE_SZ);
      if ((long)(old_top_size - 2 * SIZE_SZ) >= (long)MINSIZE) 
        FREE(chunk2mem(old_top));
    }
  }

  if (sbrked_mem > max_sbrked_mem) max_sbrked_mem = sbrked_mem;

  /* We always land on a page boundary */
  assert(((size_t)((char*)top + top_size) & (pagesz - 1)) == 0);

  return top;
}






#if __STD_C
Void_t* MALLOC(size_t bytes)
#else
Void_t* MALLOC(bytes) size_t bytes;
#endif
{
  mchunkptr victim;                  /* inspected/selected chunk */
  size_t    victim_size;             /* its size */
  int       idx;                     /* index for bin traversal */
  mbinptr   bin;                     /* associated bin */
  mchunkptr remainder;               /* remainder from a split */
  long      remainder_size;          /* its size */
  int       remainder_index;         /* its bin index */
  unsigned long block;               /* block traverser bit */
  unsigned long bb;                  /* bit vec of available blocks */
  int       bincount;                /* count empty bins to clear block */
  mbinptr   sib;                     /* bin traverser for clearing blocks */
  mchunkptr fwd;                     /* misc temp for linking */
  mchunkptr bck;                     /* misc temp for linking */

  size_t nb  = request2size(bytes);  /* padded request size; */

  /* 
    Specialized code for the first two steps is faster
    for requests corresponding to small bins so is split out.
  */

  if (is_small_request(nb))
  {
    idx = smallbin_index(nb); 

    /*  Look for exact match in bin */

    /* No traversal or size check necessary for small bins.  */
    /* Also check the next one, since it would have a remainder < MINSIZE */

    if ( ((victim = last(bin_at(idx)))   != bin_at(idx)) || 
         ((victim = last(bin_at(idx+1))) != bin_at(idx+1)))
    {
      unlink(victim, bck, fwd);
      set_inuse(victim);
      check_malloced_chunk(victim, nb);
      return chunk2mem(victim);
    }

    idx += 2; /* adjust index for loop below-- we've already scanned 2 bins */

    /* Try to use the last split-off remainder */
    if ( (victim = last_remainder->fd) != last_remainder)
    {
      victim_size = chunksize(victim);
      remainder_size = victim_size - nb;
      if (remainder_size >= 0)
      {
        if (remainder_size < (long)MINSIZE)
        {
          clear_remainder;
          set_inuse_bit_at_offset(victim, victim_size);
        }
        else
        {
          remainder = chunk_at_offset(victim, nb);
          link_remainder(remainder);
          set_head(remainder, remainder_size | PREV_INUSE);
          set_foot_size(remainder, remainder_size);
          set_head(victim, nb | PREV_INUSE);
        }
        check_malloced_chunk(victim, nb);
        return chunk2mem(victim);
      }
      else /* Place in bin -- we know it is a `small' chunk */
      {
        clear_remainder;
        smallfrontlink(victim, victim_size, remainder_index, bck, fwd);
      }
    }

  }
  else 
  {
    idx = bin_index(nb);

    /*  Look for exact match in bin */

    bin = bin_at(idx);
    if ( (victim = last(bin)) != bin)
    {
      do
      {
        victim_size = chunksize(victim);
        remainder_size = victim_size - nb;
        if (remainder_size >= 0)
        {
          if (remainder_size < MINSIZE)
          {
            unlink(victim, bck, fwd);
            set_inuse_bit_at_offset(victim, victim_size);
            check_malloced_chunk(victim, nb);
            return chunk2mem(victim);
          }
          else 
            break;
        }
      }
      while ( (victim = victim->bk) != bin);
      if (remainder_size < 0) ++idx; /* Don't bother rescanning below */
    }
    else
      ++idx;

    /* Try to use the last split-off remainder */
    if ( (victim = last_remainder->fd) != last_remainder)
    {
      victim_size = chunksize(victim);
      remainder_size = victim_size - nb;

      /* Use it only if exact or if part of a run of same size */
      /* (The size causing the split is kept in size field.) */
      if (remainder_size >= 0 && 
          (remainder_size < (long)MINSIZE || nb == last_remainder->size))
      {
        if (remainder_size < (long)MINSIZE)
        {
          clear_remainder;
          set_inuse_bit_at_offset(victim, victim_size);
        }
        else
        {
          remainder = chunk_at_offset(victim, nb);
          link_remainder(remainder);
          set_head(remainder, remainder_size | PREV_INUSE);
          set_foot_size(remainder, remainder_size);
          set_head(victim, nb | PREV_INUSE);
        }
        check_malloced_chunk(victim, nb);
        return chunk2mem(victim);
      }
      else /* Place in bin */
      {
        clear_remainder;
        backlink(victim, victim_size, remainder_index, bck, fwd);
      }
    }

  }

  /* Search for best fitting chunk by scanning bins in blockwidth units */

  block = idx2binblock(idx);
  bb = binblocks;   /* Cache as local */

  if (block <= bb)  /* if there are any possibly nonempty blocks ... */
  {

    /* get to first possibly nonempty block */
    if ( (block & bb) == 0) 
    {
      /* force to an even block boundary */
      idx = (idx & ~(BINBLOCKWIDTH - 1)) + BINBLOCKWIDTH;
      block <<= 1;
      while ((block & bb) == 0)
      {
        idx += BINBLOCKWIDTH;
        block <<= 1;
      }
    }
      
    for (;;)  /* For each possibly nonempty block ... */
    {
      bincount = BINBLOCKWIDTH; /* count empty bins to clear bit */

      do           /* For each bin in this block ... */
      { 
        bin = bin_at(idx);
        victim = last(bin);  

        if (victim != bin) /* If nonempty .. */
        {
          do                  /* Take first big enough chunk ... */
          {
            victim_size = chunksize(victim);
            remainder_size = victim_size - nb;
            if (remainder_size >= 0)
            {
              unlink(victim, bck, fwd);
              if (remainder_size < (long)MINSIZE)  
                set_inuse_bit_at_offset(victim, victim_size);
              else
              {
                remainder = chunk_at_offset(victim, nb);
                link_remainder(remainder);
                last_remainder->size = nb;
                set_head(remainder, remainder_size | PREV_INUSE);
                set_foot_size(remainder, remainder_size);
                set_head(victim, nb | PREV_INUSE);
              }
              check_malloced_chunk(victim, nb);
              return chunk2mem(victim);
            }
          } while ( (victim = victim->bk) != bin); 
          bincount = -1; /* If fail to find, disable bit clear below */
        }
        else
          --bincount;

      } while ((++idx % BINBLOCKWIDTH) != 0);

      /* Clear out the block bit. */

      if (bincount > 0) /* backtrack to try to clear a partial block */
      {
        sib = bin_at(idx - BINBLOCKWIDTH); 
        while (last(sib) == sib && --bincount > 0) sib = next_bin(sib);
      }

      if (bincount == 0)
        binblocks = bb &= ~block;

      /* Get to the next possibly nonempty block */
      if ( (block <<= 1) <= bb && (block != 0) ) 
      {
        while ((block & bb) == 0)
        {
          idx += BINBLOCKWIDTH;
          block <<= 1;
        }
      }
      else
        break;
    }
  }

  /* If fall though, use top chunk */

  victim = top;
  remainder_size = chunksize(victim) - nb;

  /* Require that there be a remainder (simplifies other processing)  */
  if (remainder_size < (long)MINSIZE)
  {
    victim = malloc_extend_top(nb);
    if (victim == 0)
      return 0;               /* propagate sbrk failure */
    else
      remainder_size = chunksize(victim) - nb;
  }

  set_head(victim, nb | PREV_INUSE);
  top = chunk_at_offset(victim, nb);
  set_head(top, remainder_size | PREV_INUSE);
  check_malloced_chunk(victim, nb);
  return chunk2mem(victim);

}




#if __STD_C
void FREE(Void_t* mem)
#else
void FREE(mem) Void_t* mem;
#endif
{
  mchunkptr p;        /* chunk corresponding to mem */
  size_t    sz;       /* its size */
  int       idx;      /* its bin index */
  mchunkptr next;     /* next contiguous chunk */
  size_t    nextsz;   /* its size */
  size_t    prevsz;   /* size of previous contiguous chunk */
  mchunkptr bck;      /* misc temp for linking */
  mchunkptr fwd;      /* misc temp for linking */

  if (mem != 0)                        /* free(0) has no effect */
  {
    p = mem2chunk(mem);

    check_inuse_chunk(p);

    sz = chunksize(p);
    next = chunk_at_offset(p, sz);
    nextsz = chunksize(next);

    if (next == top)                     /* merge with top */
    {
      sz += nextsz;
      if (!prev_inuse(p))                /* consolidate backward */
      {
        prevsz = prev_size(p);
        p = chunk_at_offset(p, -prevsz);
        sz += prevsz;
        unlink(p, bck, fwd);
      }

      set_head(p, sz | PREV_INUSE);
      top = p;
      /* If top is too big, call malloc_trim  */
      if ((unsigned long)sz >= (unsigned long)trim_threshold) 
        malloc_trim(top_pad); 
    }
    else
    {
      set_head(next, nextsz);            /* clear inuse bit for p */

      if (!prev_inuse(p))                /* consolidate backward */
      {
        prevsz = prev_size(p);
        p = chunk_at_offset(p, -prevsz);
        sz += prevsz;
        if (p->fd == last_remainder)    /* leave intact as last_remainder */
        {
          if (!(inuse_bit_at_offset(next, nextsz))) /* add forward */
          {
            sz += nextsz;
            unlink(next, bck, fwd);
          }
          set_head(p, sz | PREV_INUSE);
          set_foot_size(p, sz);
          return;
        }
        else
          unlink(p, bck, fwd);
      }

      if (!(inuse_bit_at_offset(next, nextsz)))   /* consolidate forward */
      {
        sz += nextsz;
        if (next->fd == last_remainder) /* re-insert as last_remainder */
        {
          link_remainder(p);   
          set_head(p, sz | PREV_INUSE);
          set_foot_size(p, sz);
          return;
        }
        else
          unlink(next, bck, fwd);
      }

      set_head(p, sz | PREV_INUSE);
      set_foot_size(p, sz);
      frontlink(p, sz, idx, bck, fwd);  
    }

  }
}



#if __STD_C
Void_t* REALLOC(Void_t* oldmem, size_t bytes)
#else
Void_t* REALLOC(oldmem, bytes) Void_t* oldmem; size_t bytes;
#endif
{
  size_t    nb;               /* padded request size */

  mchunkptr oldp;             /* chunk corresponding to oldmem */
  size_t    oldsize;          /* its size */

  mchunkptr newp;             /* chunk to return */
  size_t    newsize;          /* its size */
  Void_t*   newmem;           /* corresponding user mem */

  mchunkptr next;             /* next contiguous chunk after oldp */
  size_t    nextsize;         /* its size */

  mchunkptr prev;             /* previous contiguous chunk before oldp */
  size_t    prevsize;         /* its size */

  mchunkptr remainder;        /* holds split off extra space from newp */
  size_t    remainder_size;   /* its size */

  mchunkptr bck;              /* misc temp for linking */
  mchunkptr fwd;              /* misc temp for linking */

#if REALLOC_ZERO_BYTES_FREES
  if (bytes == 0) { FREE(oldmem); return 0; }
#endif


  /* realloc of null is supposed to be same as malloc */
  if (oldmem == 0) return MALLOC(bytes);

  newp = oldp = mem2chunk(oldmem);
  newsize = oldsize = chunksize(oldp);

  check_inuse_chunk(oldp);

  nb = request2size(bytes);

  if ((long)(oldsize) < (long)(nb))  
  {
    next = chunk_at_offset(oldp, oldsize);
    if (next == top || !inuse(next)) 
      nextsize = chunksize(next);
    else
      nextsize = 0;

    /* Try expanding forward */

    if (nextsize != 0)
    {
      if (next == top) 
      {
        if ((long)(nextsize + newsize) >= (long)(nb + MINSIZE))
        {
          newsize += nextsize;
          top = chunk_at_offset(oldp, nb);
          set_head(top, (newsize - nb) | PREV_INUSE);
          set_head_size(oldp, nb);
          return chunk2mem(oldp);
        }
      }
      else 
      {
        if (((long)(nextsize + newsize) >= (long)nb))
        { 
          unlink(next, bck, fwd);
          newsize  += nextsize;
          goto split;
        }
      }
    }

    /* Try shifting backwards. */

    if (!prev_inuse(oldp))
    {
      prev = prev_chunk(oldp);
      prevsize = chunksize(prev);

      /* try forward + backward first to save a later consolidation */

      if (nextsize != 0)
      {
        if (next == top) /* Expand into top only if a remainder */        
        {
          if ((long)(nextsize + prevsize + newsize) >= (long)(nb + MINSIZE))
          {
            unlink(prev, bck, fwd);
            newp = prev;
            newsize += prevsize + nextsize;
            newmem = chunk2mem(newp);
            MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
            top = chunk_at_offset(newp, nb);
            set_head(top, (newsize - nb) | PREV_INUSE);
            set_head_size(newp, nb);
            return chunk2mem(newp);
          }
        }
        else
        {
          if ((long)(nextsize + prevsize + newsize) >= (long)nb)
          {
            unlink(next, bck, fwd);
            unlink(prev, bck, fwd);
            newp = prev;
            newsize += nextsize + prevsize;
            newmem = chunk2mem(newp);
            MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
            goto split;
          }
        }

      }
      else if ((long)(prevsize + newsize) >= (long)nb)  /* backward only */
      {
        unlink(prev, bck, fwd);
        newp = prev;
        newsize += prevsize;
        newmem = chunk2mem(newp);
        MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
        goto split;
      }

    }

    /* Must allocate */

    newmem = MALLOC (bytes);

    if (newmem == 0)  /* propagate failure */
      return 0; 
    else if ( (newp = mem2chunk(newmem)) == next_chunk(oldp)) 
    {
      /* Avoid copy if newp is next chunk after oldp. */
      /* (This can only happen when new chunk is sbrk'ed.) */

      newsize += chunksize(newp);
      newp = oldp;
      goto split;
    }
    else
    {
      MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
      FREE(oldmem);
      return newmem;
    }
  }

 split:  /* split off extra room in old or expanded chunk */

  if (newsize - nb >= MINSIZE) /* split off remainder */
  {
    remainder = chunk_at_offset(newp, nb);
    remainder_size = newsize - nb;
    set_head_size(newp, nb);
    set_head(remainder, remainder_size | PREV_INUSE);
    set_inuse_bit_at_offset(remainder, remainder_size);
    FREE(chunk2mem(remainder)); /* let free() deal with it */
  }
  else
  {
    set_head_size(newp, newsize);
    set_inuse_bit_at_offset(newp, newsize);
  }

  check_inuse_chunk(newp);
  return chunk2mem(newp);
}




/* Return a pointer to space with at least the alignment requested */
/* Alignment argument must be a power of two */

#if __STD_C
Void_t* MEMALIGN(size_t alignment, size_t bytes)
#else
Void_t* MEMALIGN(alignment, bytes) size_t alignment; size_t bytes;
#endif
{
  mchunkptr p;                /* chunk obtained from malloc */
  char*     brk;              /* alignment point within p */
  mchunkptr newp;             /* chunk to return */
  size_t    newsize;          /* its size */
  size_t    leadsize;         /* leading space befor alignment point */
  mchunkptr remainder;        /* spare room at end to split off */
  long      remainder_size;   /* its size */

  /* Use an alignment that both we and the user can live with: */

  size_t align = (alignment > MINSIZE) ? alignment : MINSIZE;

  /* Call malloc with worst case padding to hit alignment; */

  size_t nb  = request2size(bytes);
  char*  m   = (char*)(MALLOC(nb + align + MINSIZE));

  if (m == 0) return 0; /* propagate failure */

  p = mem2chunk(m);

  if ((((size_t)(m)) % align) != 0) /* misaligned */
  {
    /* 
      Find an aligned spot inside chunk.
      Since we need to give back leading space in a chunk of at 
      least MINSIZE, if the first calculation places us at
      a spot with less than MINSIZE leader, we can move to the
      next aligned spot -- we've allocated enough total room so that
      this is always possible.
    */

    brk = (char*) ( (((size_t)(m + align - 1)) & -align) - SIZE_SZ );
    if ((long)(brk - (char*)(p)) < MINSIZE) brk = brk + align;

    newp = (mchunkptr)brk;
    leadsize = brk - (char*)(p);
    newsize = chunksize(p) - leadsize;

    /* give back leader, use the rest */

    set_head(newp, newsize | PREV_INUSE);
    set_inuse_bit_at_offset(newp, newsize);
    set_head_size(p, leadsize);
    FREE(chunk2mem(p));
    p = newp;
  }

  /* Also give back spare room at the end */

  remainder_size = chunksize(p) - nb;

  if (remainder_size >= (long)MINSIZE)
  {
    remainder = chunk_at_offset(p, nb);
    set_head(remainder, remainder_size | PREV_INUSE);
    set_head_size(p, nb);
    FREE(chunk2mem(remainder));
  }

  check_inuse_chunk(p);
  return chunk2mem(p);

}



/* Derivatives */

#if __STD_C
Void_t* VALLOC(size_t bytes)
#else
Void_t* VALLOC(bytes) size_t bytes;
#endif
{
  /* Cache result of getpagesize */
  static size_t malloc_pagesize = 0;

  if (malloc_pagesize == 0) malloc_pagesize = malloc_getpagesize;
  return MEMALIGN (malloc_pagesize, bytes);
}


#if __STD_C
Void_t* CALLOC(size_t n, size_t elem_size)
#else
Void_t* CALLOC(n, elem_size) size_t n; size_t elem_size;
#endif
{
  mchunkptr p;
  size_t csz;

  size_t sz = n * elem_size;
  Void_t* mem = MALLOC (sz);

  if (mem == 0) 
    return 0;
  else
  {
    p = mem2chunk(mem);
    csz = chunksize(p);
    MALLOC_ZERO(mem, csz - SIZE_SZ);
    return mem;
  }
}

#if !defined(__linux__) || !defined(__ELF__)
#if __STD_C
void cfree(Void_t *mem)
#else
void cfree(mem) Void_t *mem;
#endif
{
  free(mem);
}
#endif



/* Non-standard routines */

/* If possible, release memory back to the system. Return 1 if successful */
/* (Can only release top-most memory, in page-size units.)  */

#if __STD_C
int malloc_trim(size_t pad)
#else
int malloc_trim(pad) size_t pad;
#endif
{
  char* current_brk;
  char* new_brk;

  long top_size = chunksize(top);
  unsigned long pagesz = malloc_getpagesize;
  long extra = ((top_size - pad - MINSIZE + (pagesz-1)) / pagesz - 1) * pagesz;

  if (extra < pagesz)  /* Not enough memory to release */
    return 0;
  else
  {
    /* Test to make sure no one else called sbrk */
    current_brk = (char*)(MORECORE (0));
    if (current_brk != (char*)(top) + top_size)
      return 0;     /* Apparently we don't own memory; must fail */
    else
    {
      new_brk = (char*)(MORECORE (-extra));
      
      if (new_brk == (char*)(MORECORE_FAILURE)) /* sbrk failed? */
      {
        /* Try to figure out what we have */
        current_brk = (char*)(MORECORE (0));
        top_size = current_brk - (char*)top;
        if (top_size >= (long)MINSIZE) /* if not, we are very very dead! */
        {
          sbrked_mem = current_brk - sbrk_base;
          set_head(top, top_size | PREV_INUSE);
        }
        check_chunk(top);
        return 0; 
      }
      else
      {
        /* Success. Adjust top accordingly. */
        set_head(top, (top_size - extra) | PREV_INUSE);
        sbrked_mem -= extra;
        check_chunk(top);
        return 1;
      }
    }
  }
}



#if __STD_C
size_t malloc_usable_size(Void_t* mem)
#else
size_t malloc_usable_size(mem) Void_t* mem;
#endif
{
  mchunkptr p;
  if (mem == 0)
    return 0;
  else
  {
    p = mem2chunk(mem);
    if (!inuse(p)) return 0;
    check_inuse_chunk(p);
    return chunksize(p) - SIZE_SZ;
  }
}


static void update_mallinfo() 
{
  int i;
  mbinptr b;
  mchunkptr p;
#if DEBUG
  mchunkptr q;
#endif

  int navail = 0;
  size_t avail = chunksize(top);

  if ((long)(chunksize(top)) >= (long)MINSIZE)
    navail++;

  for (i = 1; i < NAV; ++i)
  {
    b = bin_at(i);
    for (p = last(b); p != b; p = p->bk) 
    {
#if DEBUG
      check_free_chunk(p);
      for (q = next_chunk(p); 
           q != top && inuse(q) && (long)(chunksize(q)) >= (long)MINSIZE; 
           q = next_chunk(q))
        check_inuse_chunk(q);
#endif
      avail += chunksize(p);
      navail++;
    }
  }

  current_mallinfo.ordblks = navail;
  current_mallinfo.uordblks = sbrked_mem - avail;
  current_mallinfo.fordblks = avail;
}


void malloc_stats()
{
  update_mallinfo();
  fprintf(stderr, "maximum bytes = %10u\n", (unsigned int)max_sbrked_mem);
  fprintf(stderr, "current bytes = %10u\n", (unsigned int)sbrked_mem);
  fprintf(stderr, "in use  bytes = %10u\n", (unsigned int)(current_mallinfo.uordblks));

}

struct mallinfo mallinfo()
{
  update_mallinfo();
  return current_mallinfo;
}




#if __STD_C
int mallopt(int param_number, int value)
#else
int mallopt(param_number, value) int param_number; int value;
#endif
{
  switch(param_number) 
  {
    case M_TRIM_THRESHOLD:
      trim_threshold = value; return 1; 
    case M_TOP_PAD:
      top_pad = value; return 1; 

    default:
      return 0;
  }
}
