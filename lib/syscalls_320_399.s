	.text
	# Inputs: kernel descriptor, initrd descriptor, command length, command, flags. Output: result or -1 with errno.
	.globl __crunch_kexec_file_load
	.type __crunch_kexec_file_load,@function
__crunch_kexec_file_load:
	mov %rcx, %r10
	mov $320, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_kexec_file_load,.-__crunch_kexec_file_load

	# Inputs: command, attribute buffer, buffer size. Output: result or -1 with errno.
	.globl __crunch_crunch_bpf
	.type __crunch_crunch_bpf,@function
__crunch_crunch_bpf:
	mov $321, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_crunch_bpf,.-__crunch_crunch_bpf

	# Inputs: directory, path, arguments, environment, flags. Output: -1 with errno on failure.
	.globl __crunch_execveat
	.type __crunch_execveat,@function
__crunch_execveat:
	mov %rcx, %r10
	mov $322, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_execveat,.-__crunch_execveat

	# Inputs: flags. Output: descriptor or -1 with errno.
	.globl __crunch_userfaultfd
	.type __crunch_userfaultfd,@function
__crunch_userfaultfd:
	mov $323, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_userfaultfd,.-__crunch_userfaultfd

	# Inputs: command, flags, CPU. Output: result or -1 with errno.
	.globl __crunch_membarrier
	.type __crunch_membarrier,@function
__crunch_membarrier:
	mov $324, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_membarrier,.-__crunch_membarrier

	# Inputs: address, length, flags. Output: result or -1 with errno.
	.globl __crunch_mlock2
	.type __crunch_mlock2,@function
__crunch_mlock2:
	mov $325, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_mlock2,.-__crunch_mlock2

	# Inputs: input, input offset, output, output offset, length, flags. Output: byte count or -1 with errno.
	.globl __crunch_copy_file_range
	.type __crunch_copy_file_range,@function
__crunch_copy_file_range:
	mov %rcx, %r10
	mov $326, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_copy_file_range,.-__crunch_copy_file_range

	# Inputs: descriptor, vectors, count, 64-bit offset, flags. Output: byte count or -1 with errno.
	.globl __crunch_preadv2
	.type __crunch_preadv2,@function
__crunch_preadv2:
	mov %r8d, %r9d
	mov %rcx, %r10
	xor %r8d, %r8d
	mov $327, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_preadv2,.-__crunch_preadv2

	# Inputs: descriptor, vectors, count, 64-bit offset, flags. Output: byte count or -1 with errno.
	.globl __crunch_pwritev2
	.type __crunch_pwritev2,@function
__crunch_pwritev2:
	mov %r8d, %r9d
	mov %rcx, %r10
	xor %r8d, %r8d
	mov $328, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_pwritev2,.-__crunch_pwritev2

	# Inputs: address, length, protection, key. Output: result or -1 with errno.
	.globl __crunch_pkey_mprotect
	.type __crunch_pkey_mprotect,@function
__crunch_pkey_mprotect:
	mov %rcx, %r10
	mov $329, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_pkey_mprotect,.-__crunch_pkey_mprotect

	# Inputs: flags, rights. Output: key or -1 with errno.
	.globl __crunch_pkey_alloc
	.type __crunch_pkey_alloc,@function
__crunch_pkey_alloc:
	mov $330, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_pkey_alloc,.-__crunch_pkey_alloc

	# Inputs: key. Output: result or -1 with errno.
	.globl __crunch_pkey_free
	.type __crunch_pkey_free,@function
__crunch_pkey_free:
	mov $331, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_pkey_free,.-__crunch_pkey_free

	# Inputs: directory, path, flags, mask, result. Output: result or -1 with errno.
	.globl __crunch_crunch_statx
	.type __crunch_crunch_statx,@function
__crunch_crunch_statx:
	mov %rcx, %r10
	mov $332, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_crunch_statx,.-__crunch_crunch_statx

	# Inputs: context, minimum, maximum, events, timeout, signals. Output: event count or -1 with errno.
	.globl __crunch_crunch_io_pgetevents
	.type __crunch_crunch_io_pgetevents,@function
__crunch_crunch_io_pgetevents:
	mov %rcx, %r10
	mov $333, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_crunch_io_pgetevents,.-__crunch_crunch_io_pgetevents

	# Inputs: area, length, flags, signature. Output: result or -1 with errno.
	.globl __crunch_crunch_rseq
	.type __crunch_crunch_rseq,@function
__crunch_crunch_rseq:
	mov %rcx, %r10
	mov $334, %eax
	syscall
	jmp __crunch_syscall_result
	.size __crunch_crunch_rseq,.-__crunch_crunch_rseq

	.section .note.GNU-stack,"",@progbits
