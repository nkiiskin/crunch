	.text
	# Inputs: pidfd, signal, info, flags. Output: result or -1 with errno.
	.globl __crunch_pidfd_send_signal
	.type __crunch_pidfd_send_signal,@function
__crunch_pidfd_send_signal:
	mov %rcx, %r10
	mov $424, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_pidfd_send_signal,.-__crunch_pidfd_send_signal

	# Inputs: entries, parameters. Output: result or -1 with errno.
	.globl __crunch_io_uring_setup
	.type __crunch_io_uring_setup,@function
__crunch_io_uring_setup:
	mov $425, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_io_uring_setup,.-__crunch_io_uring_setup

	# Inputs: descriptor, submit, minimum, flags, arguments, argument_size. Output: result or -1 with errno.
	.globl __crunch_io_uring_enter
	.type __crunch_io_uring_enter,@function
__crunch_io_uring_enter:
	mov %rcx, %r10
	mov $426, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_io_uring_enter,.-__crunch_io_uring_enter

	# Inputs: descriptor, operation, argument, count. Output: result or -1 with errno.
	.globl __crunch_io_uring_register
	.type __crunch_io_uring_register,@function
__crunch_io_uring_register:
	mov %rcx, %r10
	mov $427, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_io_uring_register,.-__crunch_io_uring_register

	# Inputs: directory, path, flags. Output: result or -1 with errno.
	.globl __crunch_open_tree
	.type __crunch_open_tree,@function
__crunch_open_tree:
	mov $428, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_open_tree,.-__crunch_open_tree

	# Inputs: from_directory, from_path, to_directory, to_path, flags. Output: result or -1 with errno.
	.globl __crunch_move_mount
	.type __crunch_move_mount,@function
__crunch_move_mount:
	mov %rcx, %r10
	mov $429, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_move_mount,.-__crunch_move_mount

	# Inputs: name, flags. Output: result or -1 with errno.
	.globl __crunch_fsopen
	.type __crunch_fsopen,@function
__crunch_fsopen:
	mov $430, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_fsopen,.-__crunch_fsopen

	# Inputs: descriptor, command, key, value, auxiliary. Output: result or -1 with errno.
	.globl __crunch_fsconfig
	.type __crunch_fsconfig,@function
__crunch_fsconfig:
	mov %rcx, %r10
	mov $431, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_fsconfig,.-__crunch_fsconfig

	# Inputs: descriptor, flags, attributes. Output: result or -1 with errno.
	.globl __crunch_fsmount
	.type __crunch_fsmount,@function
__crunch_fsmount:
	mov $432, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_fsmount,.-__crunch_fsmount

	# Inputs: directory, path, flags. Output: result or -1 with errno.
	.globl __crunch_fspick
	.type __crunch_fspick,@function
__crunch_fspick:
	mov $433, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_fspick,.-__crunch_fspick

	# Inputs: process, flags. Output: result or -1 with errno.
	.globl __crunch_pidfd_open
	.type __crunch_pidfd_open,@function
__crunch_pidfd_open:
	mov $434, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_pidfd_open,.-__crunch_pidfd_open

	# Inputs: arguments, size, function, argument. Output: result or -1 with errno.
	.globl __crunch_crunch_clone3
	.type __crunch_crunch_clone3,@function
__crunch_crunch_clone3:
	test %rdi, %rdi
	jz .Lclone3_invalid
	test %rdx, %rdx
	jz .Lclone3_invalid
	push %r12
	push %r13
	mov %rdx, %r12
	mov %rcx, %r13
	mov $435, %eax
	syscall
	test %rax, %rax
	jz .Lclone3_child
	pop %r13
	pop %r12
	jmp __crunch_syscall_result
.Lclone3_child:
	and $-16, %rsp
	mov %r13, %rdi
	call *%r12
	mov %eax, %edi
	mov $60, %eax
	syscall
	ud2
.Lclone3_invalid:
	mov $-22, %rax
	jmp __crunch_syscall_result
	.size __crunch_crunch_clone3,.-__crunch_crunch_clone3

	# Inputs: first, last, flags. Output: result or -1 with errno.
	.globl __crunch_close_range
	.type __crunch_close_range,@function
__crunch_close_range:
	mov $436, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_close_range,.-__crunch_close_range

	# Inputs: directory, path, how, size. Output: result or -1 with errno.
	.globl __crunch_openat2
	.type __crunch_openat2,@function
__crunch_openat2:
	mov %rcx, %r10
	mov $437, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_openat2,.-__crunch_openat2

	# Inputs: pidfd, descriptor, flags. Output: result or -1 with errno.
	.globl __crunch_pidfd_getfd
	.type __crunch_pidfd_getfd,@function
__crunch_pidfd_getfd:
	mov $438, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_pidfd_getfd,.-__crunch_pidfd_getfd

	# Inputs: directory, path, mode, flags. Output: result or -1 with errno.
	.globl __crunch_faccessat2
	.type __crunch_faccessat2,@function
__crunch_faccessat2:
	mov %rcx, %r10
	mov $439, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_faccessat2,.-__crunch_faccessat2

	# Inputs: pidfd, vectors, count, advice, flags. Output: result or -1 with errno.
	.globl __crunch_process_madvise
	.type __crunch_process_madvise,@function
__crunch_process_madvise:
	mov %rcx, %r10
	mov $440, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_process_madvise,.-__crunch_process_madvise

	# Inputs: descriptor, events, count, timeout, mask. Output: result or -1 with errno.
	.globl __crunch_crunch_epoll_pwait2
	.type __crunch_crunch_epoll_pwait2,@function
__crunch_crunch_epoll_pwait2:
	mov %rcx, %r10
	mov $8, %r9d
	mov $441, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_crunch_epoll_pwait2,.-__crunch_crunch_epoll_pwait2

	# Inputs: directory, path, flags, attributes, size. Output: result or -1 with errno.
	.globl __crunch_mount_setattr
	.type __crunch_mount_setattr,@function
__crunch_mount_setattr:
	mov %rcx, %r10
	mov $442, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_mount_setattr,.-__crunch_mount_setattr

	# Inputs: descriptor, command, id, address. Output: result or -1 with errno.
	.globl __crunch_quotactl_fd
	.type __crunch_quotactl_fd,@function
__crunch_quotactl_fd:
	mov %rcx, %r10
	mov $443, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_quotactl_fd,.-__crunch_quotactl_fd

	# Inputs: attributes, size, flags. Output: result or -1 with errno.
	.globl __crunch_landlock_create_ruleset
	.type __crunch_landlock_create_ruleset,@function
__crunch_landlock_create_ruleset:
	mov $444, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_landlock_create_ruleset,.-__crunch_landlock_create_ruleset

	# Inputs: descriptor, type, attributes, flags. Output: result or -1 with errno.
	.globl __crunch_landlock_add_rule
	.type __crunch_landlock_add_rule,@function
__crunch_landlock_add_rule:
	mov %rcx, %r10
	mov $445, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_landlock_add_rule,.-__crunch_landlock_add_rule

	# Inputs: descriptor, flags. Output: result or -1 with errno.
	.globl __crunch_landlock_restrict_self
	.type __crunch_landlock_restrict_self,@function
__crunch_landlock_restrict_self:
	mov $446, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_landlock_restrict_self,.-__crunch_landlock_restrict_self

	# Inputs: flags. Output: result or -1 with errno.
	.globl __crunch_memfd_secret
	.type __crunch_memfd_secret,@function
__crunch_memfd_secret:
	mov $447, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_memfd_secret,.-__crunch_memfd_secret

	# Inputs: pidfd, flags. Output: result or -1 with errno.
	.globl __crunch_process_mrelease
	.type __crunch_process_mrelease,@function
__crunch_process_mrelease:
	mov $448, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_process_mrelease,.-__crunch_process_mrelease

	# Inputs: waiters, count, flags, timeout, clock_id. Output: result or -1 with errno.
	.globl __crunch_futex_waitv
	.type __crunch_futex_waitv,@function
__crunch_futex_waitv:
	mov %rcx, %r10
	mov $449, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_futex_waitv,.-__crunch_futex_waitv

	# Inputs: address, length, node, flags. Output: result or -1 with errno.
	.globl __crunch_set_mempolicy_home_node
	.type __crunch_set_mempolicy_home_node,@function
__crunch_set_mempolicy_home_node:
	mov %rcx, %r10
	mov $450, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_set_mempolicy_home_node,.-__crunch_set_mempolicy_home_node

	# Inputs: descriptor, range, result, flags. Output: result or -1 with errno.
	.globl __crunch_cachestat
	.type __crunch_cachestat,@function
__crunch_cachestat:
	mov %rcx, %r10
	mov $451, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_cachestat,.-__crunch_cachestat

	# Inputs: directory, path, mode, flags. Output: result or -1 with errno.
	.globl __crunch_fchmodat2
	.type __crunch_fchmodat2,@function
__crunch_fchmodat2:
	mov %rcx, %r10
	mov $452, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_fchmodat2,.-__crunch_fchmodat2

	# Inputs: address, size, flags. Output: result or -1 with errno.
	.globl __crunch_crunch_map_shadow_stack
	.type __crunch_crunch_map_shadow_stack,@function
__crunch_crunch_map_shadow_stack:
	mov $453, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_crunch_map_shadow_stack,.-__crunch_crunch_map_shadow_stack

	# Inputs: address, mask, count, flags. Output: result or -1 with errno.
	.globl __crunch_futex_wake
	.type __crunch_futex_wake,@function
__crunch_futex_wake:
	mov %rcx, %r10
	mov $454, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_futex_wake,.-__crunch_futex_wake

	# Inputs: address, value, mask, flags, timeout, clock_id. Output: result or -1 with errno.
	.globl __crunch_futex_wait
	.type __crunch_futex_wait,@function
__crunch_futex_wait:
	mov %rcx, %r10
	mov $455, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_futex_wait,.-__crunch_futex_wait

	# Inputs: waiters, flags, wake_count, requeue_count. Output: result or -1 with errno.
	.globl __crunch_futex_requeue
	.type __crunch_futex_requeue,@function
__crunch_futex_requeue:
	mov %rcx, %r10
	mov $456, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_futex_requeue,.-__crunch_futex_requeue

	# Inputs: request, result, size, flags. Output: result or -1 with errno.
	.globl __crunch_statmount
	.type __crunch_statmount,@function
__crunch_statmount:
	mov %rcx, %r10
	mov $457, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_statmount,.-__crunch_statmount

	# Inputs: request, identifiers, count, flags. Output: result or -1 with errno.
	.globl __crunch_listmount
	.type __crunch_listmount,@function
__crunch_listmount:
	mov %rcx, %r10
	mov $458, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_listmount,.-__crunch_listmount

	# Inputs: attribute, contexts, size, flags. Output: result or -1 with errno.
	.globl __crunch_lsm_get_self_attr
	.type __crunch_lsm_get_self_attr,@function
__crunch_lsm_get_self_attr:
	mov %rcx, %r10
	mov $459, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_lsm_get_self_attr,.-__crunch_lsm_get_self_attr

	# Inputs: attribute, context, size, flags. Output: result or -1 with errno.
	.globl __crunch_lsm_set_self_attr
	.type __crunch_lsm_set_self_attr,@function
__crunch_lsm_set_self_attr:
	mov %rcx, %r10
	mov $460, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_lsm_set_self_attr,.-__crunch_lsm_set_self_attr

	# Inputs: identifiers, size, flags. Output: result or -1 with errno.
	.globl __crunch_lsm_list_modules
	.type __crunch_lsm_list_modules,@function
__crunch_lsm_list_modules:
	mov $461, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_lsm_list_modules,.-__crunch_lsm_list_modules

	# Inputs: address, length, flags. Output: result or -1 with errno.
	.globl __crunch_mseal
	.type __crunch_mseal,@function
__crunch_mseal:
	mov $462, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_mseal,.-__crunch_mseal

	# Inputs: directory, path, at_flags, name, arguments, size. Output: result or -1 with errno.
	.globl __crunch_setxattrat
	.type __crunch_setxattrat,@function
__crunch_setxattrat:
	mov %rcx, %r10
	mov $463, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_setxattrat,.-__crunch_setxattrat

	# Inputs: directory, path, at_flags, name, arguments, size. Output: result or -1 with errno.
	.globl __crunch_getxattrat
	.type __crunch_getxattrat,@function
__crunch_getxattrat:
	mov %rcx, %r10
	mov $464, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_getxattrat,.-__crunch_getxattrat

	# Inputs: directory, path, at_flags, list, size. Output: result or -1 with errno.
	.globl __crunch_listxattrat
	.type __crunch_listxattrat,@function
__crunch_listxattrat:
	mov %rcx, %r10
	mov $465, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_listxattrat,.-__crunch_listxattrat

	# Inputs: directory, path, at_flags, name. Output: result or -1 with errno.
	.globl __crunch_removexattrat
	.type __crunch_removexattrat,@function
__crunch_removexattrat:
	mov %rcx, %r10
	mov $466, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_removexattrat,.-__crunch_removexattrat

	# Inputs: directory, path, flags, attributes, size. Output: result or -1 with errno.
	.globl __crunch_open_tree_attr
	.type __crunch_open_tree_attr,@function
__crunch_open_tree_attr:
	mov %rcx, %r10
	mov $467, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_open_tree_attr,.-__crunch_open_tree_attr

	# Inputs: directory, path, attributes, size, flags. Output: result or -1 with errno.
	.globl __crunch_file_getattr
	.type __crunch_file_getattr,@function
__crunch_file_getattr:
	mov %rcx, %r10
	mov $468, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_file_getattr,.-__crunch_file_getattr

	# Inputs: directory, path, attributes, size, flags. Output: result or -1 with errno.
	.globl __crunch_file_setattr
	.type __crunch_file_setattr,@function
__crunch_file_setattr:
	mov %rcx, %r10
	mov $469, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_file_setattr,.-__crunch_file_setattr

	# Inputs: request, identifiers, count, flags. Output: result or -1 with errno.
	.globl __crunch_listns
	.type __crunch_listns,@function
__crunch_listns:
	mov %rcx, %r10
	mov $470, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_listns,.-__crunch_listns

	# Inputs: none. Output: result or -1 with errno.
	.globl __crunch_rseq_slice_yield
	.type __crunch_rseq_slice_yield,@function
__crunch_rseq_slice_yield:
	mov $471, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_rseq_slice_yield,.-__crunch_rseq_slice_yield

	# Inputs: descriptor, flags. Output: result or -1 with errno.
	.globl __crunch_fchroot
	.type __crunch_fchroot,@function
__crunch_fchroot:
	mov $472, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_fchroot,.-__crunch_fchroot

	.section .note.GNU-stack,"",@progbits
