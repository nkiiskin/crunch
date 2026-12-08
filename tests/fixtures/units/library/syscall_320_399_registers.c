#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>
#include <sys/uio.h>

unsigned long capture[7];

__asm__(
    ".text\n"
    ".globl crunch_capture\n"
    "crunch_capture:\n"
    "mov %rax,capture(%rip)\n"
    "mov %rdi,capture+8(%rip)\n"
    "mov %rsi,capture+16(%rip)\n"
    "mov %rdx,capture+24(%rip)\n"
    "mov %r10,capture+32(%rip)\n"
    "mov %r8,capture+40(%rip)\n"
    "mov %r9,capture+48(%rip)\n"
    "xor %eax,%eax\n"
    "ret\n"
    ".globl __crunch_syscall_result\n"
    "__crunch_syscall_result:\n"
    "ret\n");

int __crunch_kexec_file_load(int, int, unsigned long, const char *, unsigned long);
int __crunch_crunch_bpf(unsigned int, void *, unsigned int);
int __crunch_execveat(int, const char *, char **, char **, int);
int __crunch_userfaultfd(int);
int __crunch_membarrier(int, unsigned int, int);
int __crunch_mlock2(const void *, size_t, int);
ssize_t __crunch_copy_file_range(int, off_t *, int, off_t *, size_t, unsigned int);
ssize_t __crunch_preadv2(int, const struct iovec *, int, off_t, int);
ssize_t __crunch_pwritev2(int, const struct iovec *, int, off_t, int);
int __crunch_pkey_mprotect(void *, size_t, int, int);
int __crunch_pkey_alloc(unsigned int, unsigned int);
int __crunch_pkey_free(int);
int __crunch_crunch_statx(int, const char *, int, unsigned int, void *);
long __crunch_crunch_io_pgetevents(unsigned long, long, long, void *, void *, const void *);
int __crunch_crunch_rseq(void *, uint32_t, int, uint32_t);

#define PTR(n) ((void *)(uintptr_t)(n))
#define CHECK(n, count) do { \
    if (capture[0] != (n)) return (n) - 319; \
    for (int i = 1; i <= (count); ++i) \
        if (capture[i] != (unsigned long)i) return (n) - 319; \
} while (0)

int main(void) {
    __crunch_kexec_file_load(1, 2, 3, PTR(4), 5); CHECK(320, 5);
    __crunch_crunch_bpf(1, PTR(2), 3); CHECK(321, 3);
    __crunch_execveat(1, PTR(2), PTR(3), PTR(4), 5); CHECK(322, 5);
    __crunch_userfaultfd(1); CHECK(323, 1);
    __crunch_membarrier(1, 2, 3); CHECK(324, 3);
    __crunch_mlock2(PTR(1), 2, 3); CHECK(325, 3);
    __crunch_copy_file_range(1, PTR(2), 3, PTR(4), 5, 6); CHECK(326, 6);
    __crunch_preadv2(1, PTR(2), 3, (off_t)0x100000004UL, 6);
    if (capture[0] != 327 || capture[1] != 1 || capture[2] != 2 ||
        capture[3] != 3 || capture[4] != 0x100000004UL ||
        capture[5] != 0 || capture[6] != 6) return 8;
    __crunch_pwritev2(1, PTR(2), 3, -1, 6);
    if (capture[0] != 328 || capture[1] != 1 || capture[2] != 2 ||
        capture[3] != 3 || capture[4] != (unsigned long)-1 ||
        capture[5] != 0 || capture[6] != 6) return 9;
    __crunch_pkey_mprotect(PTR(1), 2, 3, 4); CHECK(329, 4);
    __crunch_pkey_alloc(1, 2); CHECK(330, 2);
    __crunch_pkey_free(1); CHECK(331, 1);
    __crunch_crunch_statx(1, PTR(2), 3, 4, PTR(5)); CHECK(332, 5);
    __crunch_crunch_io_pgetevents(1, 2, 3, PTR(4), PTR(5), PTR(6)); CHECK(333, 6);
    __crunch_crunch_rseq(PTR(1), 2, 3, 4); CHECK(334, 4);
    return 0;
}
