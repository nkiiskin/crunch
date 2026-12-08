#define _GNU_SOURCE
#include <stdint.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <linux/openat2.h>
#include <linux/mount.h>
#include <linux/futex.h>
#include <linux/sched.h>
typedef struct futex_waitv linux_futex_waitv;
#define pidfd_send_signal __crunch_pidfd_send_signal
#define io_uring_setup __crunch_io_uring_setup
#define io_uring_enter __crunch_io_uring_enter
#define io_uring_register __crunch_io_uring_register
#define open_tree __crunch_open_tree
#define move_mount __crunch_move_mount
#define fsopen __crunch_fsopen
#define fsconfig __crunch_fsconfig
#define fsmount __crunch_fsmount
#define fspick __crunch_fspick
#define pidfd_open __crunch_pidfd_open
#define crunch_clone3 __crunch_crunch_clone3
#define close_range __crunch_close_range
#define openat2 __crunch_openat2
#define pidfd_getfd __crunch_pidfd_getfd
#define faccessat2 __crunch_faccessat2
#define process_madvise __crunch_process_madvise
#define crunch_epoll_pwait2 __crunch_crunch_epoll_pwait2
#define mount_setattr __crunch_mount_setattr
#define quotactl_fd __crunch_quotactl_fd
#define landlock_create_ruleset __crunch_landlock_create_ruleset
#define landlock_add_rule __crunch_landlock_add_rule
#define landlock_restrict_self __crunch_landlock_restrict_self
#define memfd_secret __crunch_memfd_secret
#define process_mrelease __crunch_process_mrelease
#define futex_waitv __crunch_futex_waitv
#define set_mempolicy_home_node __crunch_set_mempolicy_home_node
#define cachestat __crunch_cachestat
#define fchmodat2 __crunch_fchmodat2
#define crunch_map_shadow_stack __crunch_crunch_map_shadow_stack
#define futex_wake __crunch_futex_wake
#define futex_wait __crunch_futex_wait
#define futex_requeue __crunch_futex_requeue
#define statmount __crunch_statmount
#define listmount __crunch_listmount
#define lsm_get_self_attr __crunch_lsm_get_self_attr
#define lsm_set_self_attr __crunch_lsm_set_self_attr
#define lsm_list_modules __crunch_lsm_list_modules
#define mseal __crunch_mseal
#define setxattrat __crunch_setxattrat
#define getxattrat __crunch_getxattrat
#define listxattrat __crunch_listxattrat
#define removexattrat __crunch_removexattrat
#define open_tree_attr __crunch_open_tree_attr
#define file_getattr __crunch_file_getattr
#define file_setattr __crunch_file_setattr
#define listns __crunch_listns
#define rseq_slice_yield __crunch_rseq_slice_yield
#define fchroot __crunch_fchroot
#include "sys/syscall_424_472.h"

_Static_assert(sizeof(struct crunch_open_how) == sizeof(struct open_how), "open_how");
_Static_assert(sizeof(struct crunch_mount_attr) == sizeof(struct mount_attr), "mount_attr");
_Static_assert(sizeof(struct crunch_futex_waitv) == sizeof(linux_futex_waitv), "futex_waitv");
_Static_assert(sizeof(struct crunch_clone_args) == sizeof(struct clone_args), "clone_args");
_Static_assert(offsetof(struct crunch_clone_args, stack) == offsetof(struct clone_args, stack), "clone stack");

unsigned long capture[9];
unsigned long child_stack;
int child_mode;
__asm__(
    ".text\n"
    ".globl crunch_capture\n"
    "crunch_capture:\n"
    "cmp $60,%rax\n"
    "je 2f\n"
    "mov %rax,capture(%rip)\n"
    "mov %rdi,capture+8(%rip)\n"
    "mov %rsi,capture+16(%rip)\n"
    "mov %rdx,capture+24(%rip)\n"
    "mov %r10,capture+32(%rip)\n"
    "mov %r8,capture+40(%rip)\n"
    "mov %r9,capture+48(%rip)\n"
    "mov %r12,capture+56(%rip)\n"
    "mov %r13,capture+64(%rip)\n"
    "cmp $435,%rax\n"
    "jne 1f\n"
    "cmpl $0,child_mode(%rip)\n"
    "jne 3f\n"
    "mov $1,%eax\n"
    "ret\n"
    "1: xor %eax,%eax\n"
    "ret\n"
    "2: syscall\n"
    "ud2\n"
    "3: pop %r8\n"
    "mov child_stack(%rip),%rsi\n"
    "mov $17,%edi\n"
    "xor %edx,%edx\n"
    "xor %r10d,%r10d\n"
    "mov $56,%eax\n"
    "syscall\n"
    "jmp *%r8\n"
    ".globl __crunch_syscall_result\n"
    "__crunch_syscall_result:\n"
    "ret\n");

static int child(void *arg) { return (int)(uintptr_t)arg; }
#define P(n) ((void *)(uintptr_t)(n))
#define CHECK(n, count) do { \
    if (capture[0] != (n)) return (n) - 423; \
    for (int i = 1; i <= (count); ++i) \
        if (capture[i] != (unsigned long)i) return (n) - 423; \
} while (0)
int main(void) {
    pidfd_send_signal(1, 2, P(3), 4); CHECK(424, 4);
    io_uring_setup(1, P(2)); CHECK(425, 2);
    io_uring_enter(1, 2, 3, 4, P(5), 6); CHECK(426, 6);
    io_uring_register(1, 2, P(3), 4); CHECK(427, 4);
    open_tree(1, P(2), 3); CHECK(428, 3);
    move_mount(1, P(2), 3, P(4), 5); CHECK(429, 5);
    fsopen(P(1), 2); CHECK(430, 2);
    fsconfig(1, 2, P(3), P(4), 5); CHECK(431, 5);
    fsmount(1, 2, 3); CHECK(432, 3);
    fspick(1, P(2), 3); CHECK(433, 3);
    pidfd_open(1, 2); CHECK(434, 2);
    crunch_clone3(P(1), 2, child, P(4)); CHECK(435, 2);
    if (capture[7] != (uintptr_t)child || capture[8] != 4) return 12;
    close_range(1, 2, 3); CHECK(436, 3);
    openat2(1, P(2), P(3), 4); CHECK(437, 4);
    pidfd_getfd(1, 2, 3); CHECK(438, 3);
    faccessat2(1, P(2), 3, 4); CHECK(439, 4);
    process_madvise(1, P(2), 3, 4, 5); CHECK(440, 5);
    crunch_epoll_pwait2(1, P(2), 3, P(4), P(5)); CHECK(441, 5);
    if (capture[6] != 8) return 18;
    mount_setattr(1, P(2), 3, P(4), 5); CHECK(442, 5);
    quotactl_fd(1, 2, 3, P(4)); CHECK(443, 4);
    landlock_create_ruleset(P(1), 2, 3); CHECK(444, 3);
    landlock_add_rule(1, 2, P(3), 4); CHECK(445, 4);
    landlock_restrict_self(1, 2); CHECK(446, 2);
    memfd_secret(1); CHECK(447, 1);
    process_mrelease(1, 2); CHECK(448, 2);
    futex_waitv(P(1), 2, 3, P(4), 5); CHECK(449, 5);
    set_mempolicy_home_node(P(1), 2, 3, 4); CHECK(450, 4);
    cachestat(1, P(2), P(3), 4); CHECK(451, 4);
    fchmodat2(1, P(2), 3, 4); CHECK(452, 4);
    crunch_map_shadow_stack(P(1), 2, 3); CHECK(453, 3);
    futex_wake(P(1), 2, 3, 4); CHECK(454, 4);
    futex_wait(P(1), 2, 3, 4, P(5), 6); CHECK(455, 6);
    futex_requeue(P(1), 2, 3, 4); CHECK(456, 4);
    statmount(P(1), P(2), 3, 4); CHECK(457, 4);
    listmount(P(1), P(2), 3, 4); CHECK(458, 4);
    lsm_get_self_attr(1, P(2), P(3), 4); CHECK(459, 4);
    lsm_set_self_attr(1, P(2), 3, 4); CHECK(460, 4);
    lsm_list_modules(P(1), P(2), 3); CHECK(461, 3);
    mseal(P(1), 2, 3); CHECK(462, 3);
    setxattrat(1, P(2), 3, P(4), P(5), 6); CHECK(463, 6);
    getxattrat(1, P(2), 3, P(4), P(5), 6); CHECK(464, 6);
    listxattrat(1, P(2), 3, P(4), 5); CHECK(465, 5);
    removexattrat(1, P(2), 3, P(4)); CHECK(466, 4);
    open_tree_attr(1, P(2), 3, P(4), 5); CHECK(467, 5);
    file_getattr(1, P(2), P(3), 4, 5); CHECK(468, 5);
    file_setattr(1, P(2), P(3), 4, 5); CHECK(469, 5);
    listns(P(1), P(2), 3, 4); CHECK(470, 4);
    rseq_slice_yield(); CHECK(471, 0);
    fchroot(1, 2); CHECK(472, 2);
    if (crunch_clone3(0, 0, child, 0) != -22 ||
        crunch_clone3(P(1), 0, 0, 0) != -22) return 50;
    void *stack = malloc(65536);
    if (!stack) return 51;
    child_stack = (uintptr_t)stack + 65536;
    child_mode = 1;
    int pid = crunch_clone3(P(1), 2, child, P(37));
    int status;
    if (pid <= 0 || waitpid(pid, &status, 0) != pid ||
        !WIFEXITED(status) || WEXITSTATUS(status) != 37) return 52;
    free(stack);
    return 0;
}
