#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/uio.h>
#include <unistd.h>

struct crunch_statx_timestamp {
    int64_t tv_sec;
    uint32_t tv_nsec;
    int32_t reserved;
};
struct crunch_statx {
    uint32_t mask, blksize;
    uint64_t attributes;
    uint32_t nlink, uid, gid;
    uint16_t mode, spare0;
    uint64_t ino, size, blocks, attributes_mask;
    struct crunch_statx_timestamp atime, btime, ctime, mtime;
    uint32_t rdev_major, rdev_minor, dev_major, dev_minor;
    uint64_t spare[14];
};
_Static_assert(sizeof(struct crunch_statx) == sizeof(struct statx), "statx size");
_Static_assert(offsetof(struct crunch_statx, mtime) == offsetof(struct statx, stx_mtime), "statx mtime");
_Static_assert(offsetof(struct crunch_statx, size) == offsetof(struct statx, stx_size), "statx size offset");
_Static_assert(offsetof(struct crunch_statx, spare) == 144, "statx tail");

ssize_t __crunch_preadv2(int, const struct iovec *, int, off_t, int);
ssize_t __crunch_pwritev2(int, const struct iovec *, int, off_t, int);
ssize_t __crunch_copy_file_range(int, off_t *, int, off_t *, size_t, unsigned int);
int __crunch_crunch_statx(int, const char *, int, unsigned int, struct crunch_statx *);

int main(void) {
    int in = open("abi-in", O_CREAT | O_RDWR | O_TRUNC, 0600);
    int out = open("abi-out", O_CREAT | O_RDWR | O_TRUNC, 0600);
    char src[] = "xyz", dst[4] = {0};
    struct iovec writer = {src, 3}, reader = {dst, 3};
    off_t offset = 4294967300L;
    if (in < 0 || out < 0 || __crunch_pwritev2(in, &writer, 1, offset, 0) != 3 ||
        __crunch_preadv2(in, &reader, 1, offset, 0) != 3 || memcmp(src, dst, 3) ||
        lseek(in, 0, SEEK_END) != offset + 3) return 1;
    errno = 0;
    if (__crunch_pwritev2(in, &writer, 1, offset, 0x40000000) != -1 || !errno) return 2;
    if (lseek(in, offset, SEEK_SET) != offset ||
        __crunch_preadv2(in, &reader, 1, -1, 0) != 3 ||
        lseek(in, 0, SEEK_CUR) != offset + 3) return 3;
    off_t from = offset, to = 0;
    if (__crunch_copy_file_range(in, &from, out, &to, 3, 0) != 3 ||
        from != offset + 3 || to != 3) return 4;
    struct crunch_statx result;
    struct statx expected;
    if (__crunch_crunch_statx(AT_FDCWD, "abi-out", 0, STATX_BASIC_STATS, &result) ||
        syscall(SYS_statx, AT_FDCWD, "abi-out", 0, STATX_BASIC_STATS, &expected) ||
        result.size != expected.stx_size || result.ino != expected.stx_ino ||
        result.mode != expected.stx_mode) return 5;
    if (close(in) || close(out) || unlink("abi-in") || unlink("abi-out")) return 6;
    return 0;
}
