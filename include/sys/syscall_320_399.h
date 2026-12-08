#ifndef CRUNCH_SYS_SYSCALL_320_399_H
#define CRUNCH_SYS_SYSCALL_320_399_H

#include <stddef.h>
#include <stdint.h>
#include <sys/aio.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <signal.h>

struct crunch_io_sigset {
    const sigset_t* mask;
    size_t size;
};

struct crunch_statx_timestamp {
    int64_t tv_sec;
    uint32_t tv_nsec;
    int32_t reserved;
};

struct crunch_statx {
    uint32_t mask;
    uint32_t blksize;
    uint64_t attributes;
    uint32_t nlink;
    uint32_t uid;
    uint32_t gid;
    uint16_t mode;
    uint16_t spare0;
    uint64_t ino;
    uint64_t size;
    uint64_t blocks;
    uint64_t attributes_mask;
    struct crunch_statx_timestamp atime;
    struct crunch_statx_timestamp btime;
    struct crunch_statx_timestamp ctime;
    struct crunch_statx_timestamp mtime;
    uint32_t rdev_major;
    uint32_t rdev_minor;
    uint32_t dev_major;
    uint32_t dev_minor;
    uint64_t spare[14];
};

/**
 * @brief Loads a kernel image using the Linux kexec_file_load syscall.
 * @param kernel_fd Kernel image descriptor.
 * @param initrd_fd Initial RAM disk descriptor.
 * @param command_length Length of command including the terminating NUL.
 * @param command Kernel command line.
 * @param flags Linux KEXEC_FILE flags.
 * @return Zero or -1 with errno set.
 */
int kexec_file_load(int kernel_fd, int initrd_fd, unsigned long command_length, const char* command, unsigned long flags);

/**
 * @brief Invokes the Linux bpf syscall with a kernel-format attribute buffer.
 * @param command BPF command.
 * @param attributes Command-specific kernel-format attributes.
 * @param size Size of the attribute buffer.
 * @return The syscall result, or -1 with errno set.
 */
int crunch_bpf(unsigned int command, void* attributes, unsigned int size);

/**
 * @brief Executes a program relative to a directory descriptor.
 * @param directory Directory descriptor.
 * @param path Program path.
 * @param arguments Null-terminated argument vector.
 * @param environment Null-terminated environment vector.
 * @param flags Linux execveat flags.
 * @return -1 with errno set on failure; does not return on success.
 */
int execveat(int directory, const char* path, char** arguments, char** environment, int flags);

/**
 * @brief Creates a userfaultfd descriptor.
 * @param flags Linux userfaultfd flags.
 * @return A descriptor or -1 with errno set.
 */
int userfaultfd(int flags);

/**
 * @brief Invokes Linux membarrier for the given command and CPU.
 * @param command Membarrier command.
 * @param flags Command flags.
 * @param cpu_id CPU identifier when requested by flags.
 * @return The syscall result, or -1 with errno set.
 */
int membarrier(int command, unsigned int flags, int cpu_id);

/**
 * @brief Locks a range of memory using Linux mlock2.
 * @param address Start address.
 * @param length Number of bytes.
 * @param flags Linux mlock2 flags.
 * @return Zero or -1 with errno set.
 */
int mlock2(const void* address, size_t length, int flags);

/**
 * @brief Copies data between file descriptors using Linux copy_file_range.
 * @param input Input descriptor.
 * @param input_offset Optional input offset.
 * @param output Output descriptor.
 * @param output_offset Optional output offset.
 * @param length Maximum byte count.
 * @param flags Linux flags; currently zero.
 * @return Bytes copied or -1 with errno set.
 */
ssize_t copy_file_range(int input, off_t* input_offset, int output, off_t* output_offset, size_t length, unsigned int flags);

/**
 * @brief Reads vectors at an offset using Linux preadv2.
 * @param descriptor Open descriptor.
 * @param vectors Writable buffer descriptions.
 * @param count Number of vectors.
 * @param offset File offset or -1 to use the current position.
 * @param flags Linux RWF flags.
 * @return Bytes read or -1 with errno set.
 */
ssize_t preadv2(int descriptor, const struct iovec* vectors, int count, off_t offset, int flags);

/**
 * @brief Writes vectors at an offset using Linux pwritev2.
 * @param descriptor Open descriptor.
 * @param vectors Buffer descriptions.
 * @param count Number of vectors.
 * @param offset File offset or -1 to use the current position.
 * @param flags Linux RWF flags.
 * @return Bytes written or -1 with errno set.
 */
ssize_t pwritev2(int descriptor, const struct iovec* vectors, int count, off_t offset, int flags);

/**
 * @brief Changes memory protection and protection key.
 * @param address Start address.
 * @param length Number of bytes.
 * @param protection Linux memory protection flags.
 * @param key Protection key.
 * @return Zero or -1 with errno set.
 */
int pkey_mprotect(void* address, size_t length, int protection, int key);

/**
 * @brief Allocates a memory protection key.
 * @param flags Linux flags; currently zero.
 * @param rights Initial access restrictions.
 * @return A key or -1 with errno set.
 */
int pkey_alloc(unsigned int flags, unsigned int rights);

/**
 * @brief Releases a memory protection key.
 * @param key Key to release.
 * @return Zero or -1 with errno set.
 */
int pkey_free(int key);

/**
 * @brief Reads Linux statx file attributes into a 256-byte kernel-layout buffer.
 * @param directory Directory descriptor.
 * @param path File path.
 * @param flags Linux AT flags.
 * @param mask Requested attributes.
 * @param result Writable result buffer.
 * @return Zero or -1 with errno set.
 */
int crunch_statx(int directory, const char* path, int flags, unsigned int mask, struct crunch_statx* result);

/**
 * @brief Retrieves Linux AIO events with an optional temporary signal mask.
 * @param context Kernel AIO context.
 * @param minimum Minimum event count.
 * @param maximum Maximum event count.
 * @param events Writable event array.
 * @param timeout Optional writable timeout.
 * @param signals Optional kernel signal-mask descriptor, with size 8.
 * @return Event count or -1 with errno set.
 */
long crunch_io_pgetevents(aio_context_t context, long minimum, long maximum, struct io_event* events, struct timespec* timeout, const struct crunch_io_sigset* signals);

/**
 * @brief Registers or unregisters a Linux restartable-sequences area.
 * @param area Properly aligned writable kernel-format rseq area.
 * @param length Size of the area.
 * @param flags Linux rseq flags.
 * @param signature Architecture-specific signature.
 * @return Zero or -1 with errno set.
 */
int crunch_rseq(void* area, uint32_t length, int flags, uint32_t signature);

#endif
