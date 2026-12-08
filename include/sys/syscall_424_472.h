#ifndef CRUNCH_SYS_SYSCALL_424_472_H
#define CRUNCH_SYS_SYSCALL_424_472_H
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <signal.h>
#include <time.h>

struct crunch_open_how { uint64_t flags; uint64_t mode; uint64_t resolve; };
struct crunch_mount_attr { uint64_t attr_set; uint64_t attr_clr; uint64_t propagation; uint64_t userns_fd; };
struct crunch_futex_waitv { uint64_t value; uint64_t address; uint32_t flags; uint32_t reserved; };
struct crunch_cachestat_range { uint64_t offset; uint64_t length; };
struct crunch_cachestat { uint64_t cache; uint64_t dirty; uint64_t writeback; uint64_t evicted; uint64_t recently_evicted; };
struct crunch_xattr_args { uint64_t value; uint32_t size; uint32_t flags; };
struct crunch_clone_args {
    uint64_t flags; uint64_t pidfd; uint64_t child_tid; uint64_t parent_tid;
    uint64_t exit_signal; uint64_t stack; uint64_t stack_size; uint64_t tls;
    uint64_t set_tid; uint64_t set_tid_size; uint64_t cgroup;
};
typedef int (*crunch_clone3_function_t)(void*);

/**
 * @brief Send a signal using a process descriptor.
 * @param pidfd Process descriptor.
 * @param signal Signal number.
 * @param info Optional kernel-format signal information.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int pidfd_send_signal(int pidfd, int signal, const void*info, unsigned int flags);

/**
 * @brief Create an io_uring instance.
 * @param entries Requested ring entries.
 * @param parameters Writable kernel-format io_uring parameters.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int io_uring_setup(unsigned int entries, void*parameters);

/**
 * @brief Submit or wait for io_uring requests.
 * @param descriptor Ring descriptor.
 * @param submit Number of submissions.
 * @param minimum Minimum completions.
 * @param flags Linux flags.
 * @param arguments Optional kernel-format arguments.
 * @param argument_size Argument buffer size.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int io_uring_enter(unsigned int descriptor, unsigned int submit, unsigned int minimum, unsigned int flags, const void*arguments, size_t argument_size);

/**
 * @brief Register resources with an io_uring instance.
 * @param descriptor Ring descriptor.
 * @param operation Registration operation.
 * @param argument Operation-specific kernel-format argument.
 * @param count Number of arguments.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int io_uring_register(unsigned int descriptor, unsigned int operation, void*argument, unsigned int count);

/**
 * @brief Open or clone a mount tree.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int open_tree(int directory, const char*path, unsigned int flags);

/**
 * @brief Move or attach a mount tree.
 * @param from_directory Source directory descriptor.
 * @param from_path Source path.
 * @param to_directory Destination directory descriptor.
 * @param to_path Destination path.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int move_mount(int from_directory, const char*from_path, int to_directory, const char*to_path, unsigned int flags);

/**
 * @brief Create a filesystem configuration context.
 * @param name Filesystem type.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int fsopen(const char*name, unsigned int flags);

/**
 * @brief Configure a filesystem context.
 * @param descriptor Filesystem context descriptor.
 * @param command Configuration command.
 * @param key Optional key.
 * @param value Command-specific value.
 * @param auxiliary Command-specific auxiliary value.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int fsconfig(int descriptor, unsigned int command, const char*key, const void*value, int auxiliary);

/**
 * @brief Create a mount from a filesystem context.
 * @param descriptor Filesystem context descriptor.
 * @param flags Linux flags.
 * @param attributes Mount attributes.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int fsmount(int descriptor, unsigned int flags, unsigned int attributes);

/**
 * @brief Open a filesystem configuration context for a mount.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int fspick(int directory, const char*path, unsigned int flags);

/**
 * @brief Open a process descriptor.
 * @param process Process ID.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int pidfd_open(pid_t process, unsigned int flags);

/**
 * @brief Create a child that runs a callback on its supplied stack.
 * @param arguments Kernel-format clone arguments.
 * @param size Size of the arguments structure.
 * @param function Child callback.
 * @param argument Callback argument.
 * @return Returns the syscall result or -1 with errno set on failure.
 * @note The child invokes function(argument) and exits with its return value; it does not return to the caller.
 */
int crunch_clone3(const struct crunch_clone_args*arguments, size_t size, crunch_clone3_function_t function, void*argument);

/**
 * @brief Close or mark a range of descriptors.
 * @param first First descriptor.
 * @param last Last descriptor.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int close_range(unsigned int first, unsigned int last, unsigned int flags);

/**
 * @brief Open a path using an extensible kernel-format argument.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param how Open parameters.
 * @param size Size of the parameters.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int openat2(int directory, const char*path, const struct crunch_open_how*how, size_t size);

/**
 * @brief Duplicate a descriptor from another process.
 * @param pidfd Process descriptor.
 * @param descriptor Target descriptor.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int pidfd_getfd(int pidfd, int descriptor, unsigned int flags);

/**
 * @brief Check file access with flags.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param mode Access mode.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int faccessat2(int directory, const char*path, int mode, int flags);

/**
 * @brief Advise on another process's memory ranges.
 * @param pidfd Process descriptor.
 * @param vectors Memory ranges.
 * @param count Number of ranges.
 * @param advice Advice.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
ssize_t process_madvise(int pidfd, const struct iovec*vectors, size_t count, int advice, unsigned int flags);

/**
 * @brief Wait for epoll events with a kernel-format signal mask.
 * @param descriptor Epoll descriptor.
 * @param events Writable kernel-format event array.
 * @param count Maximum event count.
 * @param timeout Optional timeout.
 * @param mask Optional kernel signal mask.
 * @return Returns the syscall result or -1 with errno set on failure.
 * @note The Linux signal mask is 8 bytes; events use the packed Linux epoll layout.
 */
int crunch_epoll_pwait2(int descriptor, void*events, int count, const struct timespec*timeout, const sigset_t*mask);

/**
 * @brief Change mount attributes.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param flags Linux flags.
 * @param attributes Kernel-format attributes.
 * @param size Attribute structure size.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int mount_setattr(int directory, const char*path, unsigned int flags, const struct crunch_mount_attr*attributes, size_t size);

/**
 * @brief Perform a quota operation on a mount descriptor.
 * @param descriptor Mount descriptor.
 * @param command Quota command.
 * @param id Quota identifier.
 * @param address Command-specific kernel-format buffer.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int quotactl_fd(unsigned int descriptor, unsigned int command, unsigned int id, void*address);

/**
 * @brief Create or query a Landlock ruleset.
 * @param attributes Optional kernel-format ruleset attributes.
 * @param size Attribute buffer size.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int landlock_create_ruleset(const void*attributes, size_t size, unsigned int flags);

/**
 * @brief Add a rule to a Landlock ruleset.
 * @param descriptor Ruleset descriptor.
 * @param type Rule type.
 * @param attributes Kernel-format rule attributes.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int landlock_add_rule(int descriptor, int type, const void*attributes, unsigned int flags);

/**
 * @brief Restrict the current thread using a Landlock ruleset.
 * @param descriptor Ruleset descriptor.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int landlock_restrict_self(int descriptor, unsigned int flags);

/**
 * @brief Create a secret-memory descriptor.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int memfd_secret(unsigned int flags);

/**
 * @brief Release memory of a terminating process.
 * @param pidfd Process descriptor.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int process_mrelease(int pidfd, unsigned int flags);

/**
 * @brief Wait on a vector of futexes.
 * @param waiters Kernel-format waiter array.
 * @param count Number of waiters.
 * @param flags Linux flags.
 * @param timeout Optional absolute timeout.
 * @param clock_id Timeout clock identifier.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int futex_waitv(struct crunch_futex_waitv*waiters, unsigned int count, unsigned int flags, struct timespec*timeout, int clock_id);

/**
 * @brief Set the home NUMA node for a memory range.
 * @param address Range start.
 * @param length Range length.
 * @param node Home node.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int set_mempolicy_home_node(void*address, size_t length, unsigned long node, unsigned long flags);

/**
 * @brief Query cached pages in a file range.
 * @param descriptor File descriptor.
 * @param range Range to inspect.
 * @param result Writable statistics.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int cachestat(unsigned int descriptor, const struct crunch_cachestat_range*range, struct crunch_cachestat*result, unsigned int flags);

/**
 * @brief Change file mode with flags.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param mode File mode.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int fchmodat2(int directory, const char*path, mode_t mode, unsigned int flags);

/**
 * @brief Map a shadow stack.
 * @param address Requested address.
 * @param size Mapping size.
 * @param flags Linux flags.
 * @return Returns a mapped address or (void*)-1 with errno set on failure.
 */
void* crunch_map_shadow_stack(void*address, size_t size, unsigned int flags);

/**
 * @brief Wake waiters on a futex.
 * @param address Futex address.
 * @param mask Waiter mask.
 * @param count Maximum waiters to wake.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int futex_wake(void*address, unsigned long mask, int count, unsigned int flags);

/**
 * @brief Wait on a futex with a mask and optional timeout.
 * @param address Futex address.
 * @param value Expected value.
 * @param mask Waiter mask.
 * @param flags Linux flags.
 * @param timeout Optional timeout.
 * @param clock_id Timeout clock identifier.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int futex_wait(void*address, unsigned long value, unsigned long mask, unsigned int flags, struct timespec*timeout, int clock_id);

/**
 * @brief Wake and requeue futex waiters.
 * @param waiters Two kernel-format waiter descriptors.
 * @param flags Linux flags.
 * @param wake_count Maximum wake count.
 * @param requeue_count Maximum requeue count.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int futex_requeue(struct crunch_futex_waitv*waiters, unsigned int flags, int wake_count, int requeue_count);

/**
 * @brief Query mount attributes.
 * @param request Kernel-format mount request.
 * @param result Writable kernel-format result.
 * @param size Result buffer size.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int statmount(const void*request, void*result, size_t size, unsigned int flags);

/**
 * @brief List mount identifiers.
 * @param request Kernel-format mount request.
 * @param identifiers Writable identifier array.
 * @param count Array capacity.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
long listmount(const void*request, uint64_t*identifiers, size_t count, unsigned int flags);

/**
 * @brief Get Linux security module attributes.
 * @param attribute Attribute identifier.
 * @param contexts Writable kernel-format context buffer.
 * @param size Input and output buffer size.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int lsm_get_self_attr(unsigned int attribute, void*contexts, uint32_t*size, unsigned int flags);

/**
 * @brief Set a Linux security module attribute.
 * @param attribute Attribute identifier.
 * @param context Kernel-format context.
 * @param size Context buffer size.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int lsm_set_self_attr(unsigned int attribute, const void*context, uint32_t size, unsigned int flags);

/**
 * @brief List active Linux security modules.
 * @param identifiers Writable identifier array.
 * @param size Input and output buffer size.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int lsm_list_modules(uint64_t*identifiers, uint32_t*size, unsigned int flags);

/**
 * @brief Seal a memory range.
 * @param address Range start.
 * @param length Range length.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int mseal(void*address, size_t length, unsigned long flags);

/**
 * @brief Set an extended attribute relative to a descriptor.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param at_flags Path resolution flags.
 * @param name Attribute name.
 * @param arguments Kernel-format value and flags.
 * @param size Argument structure size.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int setxattrat(int directory, const char*path, unsigned int at_flags, const char*name, const struct crunch_xattr_args*arguments, size_t size);

/**
 * @brief Get an extended attribute relative to a descriptor.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param at_flags Path resolution flags.
 * @param name Attribute name.
 * @param arguments Kernel-format value buffer.
 * @param size Argument structure size.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
ssize_t getxattrat(int directory, const char*path, unsigned int at_flags, const char*name, struct crunch_xattr_args*arguments, size_t size);

/**
 * @brief List extended attributes relative to a descriptor.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param at_flags Path resolution flags.
 * @param list Writable name buffer.
 * @param size Buffer size.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
ssize_t listxattrat(int directory, const char*path, unsigned int at_flags, char*list, size_t size);

/**
 * @brief Remove an extended attribute relative to a descriptor.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param at_flags Path resolution flags.
 * @param name Attribute name.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int removexattrat(int directory, const char*path, unsigned int at_flags, const char*name);

/**
 * @brief Open or clone a mount tree with attributes.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param flags Linux flags.
 * @param attributes Kernel-format attributes.
 * @param size Attribute structure size.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int open_tree_attr(int directory, const char*path, unsigned int flags, const struct crunch_mount_attr*attributes, size_t size);

/**
 * @brief Get extensible file attributes.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param attributes Writable kernel-format attributes.
 * @param size Attribute buffer size.
 * @param flags Path resolution flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int file_getattr(int directory, const char*path, void*attributes, size_t size, unsigned int flags);

/**
 * @brief Set extensible file attributes.
 * @param directory Directory descriptor.
 * @param path Path.
 * @param attributes Kernel-format attributes.
 * @param size Attribute buffer size.
 * @param flags Path resolution flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int file_setattr(int directory, const char*path, const void*attributes, size_t size, unsigned int flags);

/**
 * @brief List namespace identifiers.
 * @param request Kernel-format namespace request.
 * @param identifiers Writable identifier array.
 * @param count Array capacity.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
long listns(const void*request, uint64_t*identifiers, size_t count, unsigned int flags);

/**
 * @brief Yield a restartable-sequence time-slice extension.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int rseq_slice_yield(void);

/**
 * @brief Change the root directory using a descriptor.
 * @param descriptor Directory descriptor.
 * @param flags Linux flags.
 * @return Returns the syscall result or -1 with errno set on failure.
 */
int fchroot(int descriptor, unsigned int flags);

#endif
