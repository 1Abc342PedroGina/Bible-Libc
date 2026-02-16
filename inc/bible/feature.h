#ifndef _BIBLE_FEATURES_H
#define _BIBLE_FEATURES_H

/* SPDX-License-Identifier: GPL-3.0 OR MPL-1.1-or-later */

#if defined(_ALL_BIBLE_SOURCE) && !defined(_BIBLE_FULL_SOURCE)
#define _BIBLE_FULL_SOURCE 1
#endif

#if defined(_BIBLE_BSD_COMPAT) && !defined(_BIBLE_SYSV_COMPAT)
#define _BIBLE_SYSV_COMPAT 1
#endif

/* -------------------- Default Feature Selection -------------------- */
/* If no specific feature set is requested, enable modern Bible API */
#if !defined(_BIBLE_SOURCE) && !defined(_BIBLE_CORE_SOURCE) \
 && !defined(_BIBLE_EXTENDED_SOURCE) && !defined(_BIBLE_FULL_SOURCE) \
 && !defined(_BIBLE_BSD_COMPAT) && !defined(_BIBLE_SYSV_COMPAT) \
 && !defined(__STRICT_BIBLE__)
#define _BIBLE_SOURCE 1
#define _BIBLE_CORE_SOURCE 200809L
#define _BIBLE_EXTENDED_SOURCE 1
#endif

/* -------------------- Version Detection -------------------- */
/* Bible Kernel versions and their capabilities */
#define __BIBLE_KERNEL_VERSION(major, minor, patch) \
    (((major) << 24) | ((minor) << 16) | ((patch) << 8))

#define __BIBLE_KERNEL_CODE 0x4249424C  /* 'BIBL' in ASCII */

/* Current Bible Kernel version (example: 1.0.0) */
#define __BIBLE_VERSION__ __BIBLE_KERNEL_VERSION(1, 0, 0)

/* -------------------- C Standard Version Adaptations -------------------- */
#if __STDC_VERSION__ >= 199901L
#define __bible_restrict restrict
#elif !defined(__GNUC__)
#define __bible_restrict
#endif

#if __STDC_VERSION__ >= 199901L || defined(__cplusplus)
#define __bible_inline inline
#elif !defined(__GNUC__)
#define __bible_inline
#endif

/* -------------------- C11 Noreturn Support -------------------- */
#if __STDC_VERSION__ >= 201112L
/* Already have _Noreturn from C11 */
#elif defined(__GNUC__)
#define _Noreturn __attribute__((__noreturn__))
#else
#define _Noreturn
#endif

/* -------------------- Deprecated Function Attributes -------------------- */
#if defined(__GNUC__)
#define __bible_deprecated __attribute__((deprecated))
#define __bible_unused __attribute__((unused))
#define __bible_used __attribute__((used))
#define __bible_aligned(x) __attribute__((aligned(x)))
#define __bible_packed __attribute__((packed))
#else
#define __bible_deprecated
#define __bible_unused
#define __bible_used
#define __bible_aligned(x)
#define __bible_packed
#endif

/* -------------------- Branch Prediction Hints -------------------- */
#if defined(__GNUC__)
#define __bible_likely(x)   __builtin_expect(!!(x), 1)
#define __bible_unlikely(x) __builtin_expect(!!(x), 0)
#else
#define __bible_likely(x)   (x)
#define __bible_unlikely(x) (x)
#endif

/* -------------------- Compiler Barriers and Optimization -------------------- */
#if defined(__GNUC__)
#define __bible_barrier() __asm__ volatile("" ::: "memory")
#define __bible_prefetch(x) __builtin_prefetch(x)
#else
#define __bible_barrier()
#define __bible_prefetch(x)
#endif

/* -------------------- Symbol Versioning -------------------- */
#define __bible_public   __attribute__((visibility("default")))
#define __bible_hidden   __attribute__((visibility("hidden")))
#define __bible_internal __attribute__((visibility("internal")))

/* -------------------- Redirection Macros -------------------- */
#define __bible_redirect(x, y) __typeof__(x) x __asm__(#y)

/* -------------------- Architecture-Specific Features -------------------- */
#if defined(__i386__) || defined(__x86_64__)
#define __bible_x86 1
#define __bible_syscall_via_sysenter 1
#define __bible_syscall_via_int80   1
#define __bible_syscall_via_syscall 1
#elif defined(__arm__) || defined(__aarch64__)
#define __bible_arm 1
#define __bible_syscall_via_svc 1
#elif defined(__powerpc__) || defined(__powerpc64__)
#define __bible_ppc 1
#define __bible_syscall_via_sc 1
#elif defined(__mips__)
#define __bible_mips 1
#define __bible_syscall_via_syscall 1
#endif

/* -------------------- Endianness Detection -------------------- */
#if defined(__BYTE_ORDER__)
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define __bible_little_endian 1
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define __bible_big_endian 1
#endif
#endif

/* -------------------- Large File Support -------------------- */
#if defined(_BIBLE_LARGEFILE64_SOURCE)
#define __bible_off_t_64 1
#define __bible_lseek64 1
#define __bible_mmap64 1
#endif

/* -------------------- Thread-Safety Features -------------------- */
#if defined(_BIBLE_THREAD_SAFE)
#define __bible_thread_safe 1
#define __bible_errno_thread_local _Thread_local
#else
#define __bible_thread_safe 0
#define __bible_errno_thread_local
#endif

/* -------------------- Debug and Tracing Features -------------------- */
#if defined(_BIBLE_DEBUG)
#define __bible_debug 1
#define __bible_trace_syscalls 1
#define __bible_validate_pointers 1
#else
#define __bible_debug 0
#endif

/* -------------------- POSIX Compatibility Mode -------------------- */
#if defined(_BIBLE_POSIX_COMPAT)
#define __bible_posix_mode 1
#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700
#else
#define __bible_posix_mode 0
#endif

/* -------------------- Security Features -------------------- */
#if defined(_BIBLE_SECURE)
#define __bible_secure 1
#define __bible_stack_protector 1
#define __bible_fortify_source 1
#define __bible_relro 1
#define __bible_bind_now 1
#else
#define __bible_secure 0
#endif

/* -------------------- Real-Time Extensions -------------------- */
#if defined(_BIBLE_RT)
#define __bible_rt_extensions 1
#define __bible_high_res_timers 1
#define __bible_priorities 1
#endif

/* -------------------- Bible Kernel-Specific Types -------------------- */
#define __bible_api_version __BIBLE_VERSION__
#define __bible_kernel_code __BIBLE_KERNEL_CODE

/* -------------------- Deprecated Feature Warnings -------------------- */
#if defined(_BIBLE_DEPRECATED_WARNINGS)
#define __bible_deprecated_msg(msg) __attribute__((deprecated(msg)))
#else
#define __bible_deprecated_msg(msg)
#endif

#endif /* _BIBLE_FEATURES_H */
