// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics \
// RUN:   -fptrauth-calls \
// RUN:   -fptrauth-returns \
// RUN:   -fptrauth-auth-traps \
// RUN:   -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination \
// RUN:   -fptrauth-elf-got \
// RUN:   -fptrauth-indirect-gotos \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-function-pointer-type-discrimination %s | \
// RUN:   FileCheck %s --check-prefix=ALL

// RUN: %clang_cc1 -triple aarch64-freebsd -emit-llvm -o - \
// RUN:   %s | FileCheck %s --check-prefix=ABSENT

// RUN: %clang_cc1 -triple aarch64-darwin -emit-llvm -o - \
// RUN:   %s | FileCheck %s --check-prefix=ABSENT

// RUN: %clang_cc1 -triple aarch64-windows -emit-llvm -o - \
// RUN:   %s | FileCheck %s --check-prefix=ABSENT

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   %s | FileCheck %s --check-prefix=NONE

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics %s | FileCheck %s --check-prefix=INTRIN

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-calls %s | FileCheck %s --check-prefix=CALL

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-returns %s | FileCheck %s --check-prefix=RET

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-auth-traps %s | FileCheck %s --check-prefix=TRAP

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-calls -fptrauth-vtable-pointer-address-discrimination %s | \
// RUN:   FileCheck %s --check-prefix=VPTRADDR

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-calls -fptrauth-vtable-pointer-type-discrimination %s | \
// RUN:   FileCheck %s --check-prefix=VPTRTYPE

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-calls -fptrauth-init-fini %s | \
// RUN:   FileCheck %s --check-prefix=INITFINI

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-calls -fptrauth-init-fini -fptrauth-init-fini-address-discrimination %s | \
// RUN:   FileCheck %s --check-prefix=INITFINIADDR

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-elf-got %s | FileCheck %s --check-prefix=ELFGOT

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-indirect-gotos %s | FileCheck %s --check-prefix=GOTOS

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-calls -fptrauth-type-info-vtable-pointer-discrimination %s | \
// RUN:   FileCheck %s --check-prefix=TYPEINFO

// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-calls -fptrauth-function-pointer-type-discrimination %s | \
// RUN:   FileCheck %s --check-prefix=FPTRTYPE

/// Check pauthabi-platform is non zero
// RUN not %clang_cc1 -triple aarch64-none-elf -emit-llvm -o - \
// RUN -mpauthabi-platform=0 2>&1 | FileCheck %s --check-prefix=PLATFORM-ERR

/// Derive baremetal signing-schema from -fptrauth options
// RUN: %clang_cc1 -triple aarch64-none-elf -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics -fptrauth-calls -fptrauth-returns \
// RUN:   -fptrauth-auth-traps -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-indirect-gotos -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination -faarch64-jump-table-hardening \
// RUN:   -fptrauth-elf-got \
// RUN:   -mpauthabi-platform=0x1 %s | \
// RUN:   FileCheck %s --check-prefix=BAREMETAL

/// Can manually set the version if it matches the flags.
// RUN: %clang_cc1 -triple aarch64-none-elf -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics -fptrauth-calls -fptrauth-returns \
// RUN:   -fptrauth-auth-traps -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-indirect-gotos -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination -faarch64-jump-table-hardening \
// RUN:   -fptrauth-elf-got \
// RUN:   -mpauthabi-platform=0x1 -mpauthabi-version=72057594037927975 %s | \
// RUN:   FileCheck %s --check-prefix=BAREMETAL

/// baremetal strict signing-schema from -fptrauth options
/// add -fptrauth-function-pointer-type-discrimination
// RUN: %clang_cc1 -triple aarch64-none-elf -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics -fptrauth-calls -fptrauth-returns \
// RUN:   -fptrauth-auth-traps -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-indirect-gotos -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination -faarch64-jump-table-hardening \
// RUN:   -fptrauth-elf-got \
// RUN:   -fptrauth-function-pointer-type-discrimination \
// RUN:   -mpauthabi-platform=0x1 %s | \
// RUN:   FileCheck %s --check-prefix=BAREMETAL-STRICT

/// baremetal strict with global = b key and local = a key
/// add -fptrauth-function-pointer-type-discrimination
// RUN: %clang_cc1 -triple aarch64-none-elf -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics -fptrauth-calls -fptrauth-returns \
// RUN:   -fptrauth-auth-traps -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-indirect-gotos -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination -faarch64-jump-table-hardening \
// RUN:   -fptrauth-elf-got \
// RUN:   -fptrauth-function-pointer-type-discrimination \
// RUN:   -fptrauth-global-code-key=ib \
// RUN:   -fptrauth-global-data-key=db \
// RUN:   -fptrauth-local-code-key=ia \
// RUN:   -fptrauth-local-data-key=da \
// RUN:   -mpauthabi-platform=0x1 %s | \
// RUN:   FileCheck %s --check-prefix=BAREMETAL-STRICT-KEYS

/// Error detected for flag mismatch
// RUN: not %clang_cc1 -triple aarch64-none-elf -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics -fptrauth-calls -fptrauth-returns \
// RUN:   -fptrauth-auth-traps -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-indirect-gotos -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination -faarch64-jump-table-hardening \
// RUN:   -fptrauth-elf-got \
// RUN:   -mpauthabi-platform=0x1 -mpauthabi-version=1 %s 2>&1 | \
// RUN:   FileCheck %s --check-prefix=BAREMETAL-ERR

/// Derive linux profile signing-schema from -fptrauth options
/// remove -fptrauth-elf-got from bare-metal.
// RUN: %clang_cc1 -triple aarch64-linux-gnu -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics -fptrauth-calls -fptrauth-returns \
// RUN:   -fptrauth-auth-traps -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-indirect-gotos -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination -faarch64-jump-table-hardening \
// RUN:   -mpauthabi-platform=0x2 %s | \
// RUN:   FileCheck %s --check-prefix=LINUX-PROFILE

/// Can set the platform to the default pauthtest
// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics \
// RUN:   -fptrauth-calls \
// RUN:   -fptrauth-returns \
// RUN:   -fptrauth-auth-traps \
// RUN:   -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination \
// RUN:   -fptrauth-elf-got \
// RUN:   -fptrauth-indirect-gotos \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-function-pointer-type-discrimination %s \
// RUN:   -mpauthabi-platform=0x10000002 | \
// RUN:   FileCheck %s --check-prefix=ALL

/// Custom platform without top-bit set uses pauthtest signing-schema
// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics \
// RUN:   -fptrauth-calls \
// RUN:   -fptrauth-returns \
// RUN:   -fptrauth-auth-traps \
// RUN:   -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination \
// RUN:   -fptrauth-elf-got \
// RUN:   -fptrauth-indirect-gotos \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-function-pointer-type-discrimination %s \
// RUN:   -mpauthabi-platform=0x0100000000000000 | \
// RUN:   FileCheck %s --check-prefix=CUSTOM-NOPROFILE

/// Custom platform with top-bit set uses pauthtest signing-schema
/// for bottom 16-bits, the pauthtest schema is shifted left 16.
// RUN: %clang_cc1 -triple aarch64-linux -emit-llvm -o - \
// RUN:   -fptrauth-intrinsics \
// RUN:   -fptrauth-calls \
// RUN:   -fptrauth-returns \
// RUN:   -fptrauth-auth-traps \
// RUN:   -fptrauth-vtable-pointer-address-discrimination \
// RUN:   -fptrauth-vtable-pointer-type-discrimination \
// RUN:   -fptrauth-init-fini \
// RUN:   -fptrauth-init-fini-address-discrimination \
// RUN:   -fptrauth-elf-got \
// RUN:   -fptrauth-indirect-gotos \
// RUN:   -fptrauth-type-info-vtable-pointer-discrimination \
// RUN:   -fptrauth-function-pointer-type-discrimination %s \
// RUN:   -mpauthabi-platform=0x8000000000000000 | \
// RUN:   FileCheck %s --check-prefix=CUSTOM-PROFILE

// ALL: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// ALL: !{i32 1, !"aarch64-elf-pauthabi-version", i64 4095}

// ABSENT-NOT: aarch64-elf-pauthabi

// NONE: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// NONE: !{i32 1, !"aarch64-elf-pauthabi-version", i64 0}

// INTRIN: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// INTRIN: !{i32 1, !"aarch64-elf-pauthabi-version", i64 1}

// CALL: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// CALL: !{i32 1, !"aarch64-elf-pauthabi-version", i64 2}

// RET: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// RET: !{i32 1, !"aarch64-elf-pauthabi-version", i64 4}

// TRAP: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// TRAP: !{i32 1, !"aarch64-elf-pauthabi-version", i64 8}

// VPTRADDR: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// VPTRADDR: !{i32 1, !"aarch64-elf-pauthabi-version", i64 18}

// VPTRTYPE: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// VPTRTYPE: !{i32 1, !"aarch64-elf-pauthabi-version", i64 34}

// INITFINI: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// INITFINI: !{i32 1, !"aarch64-elf-pauthabi-version", i64 66}

// INITFINIADDR: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// INITFINIADDR: !{i32 1, !"aarch64-elf-pauthabi-version", i64 194}

// ELFGOT: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// ELFGOT: !{i32 1, !"aarch64-elf-pauthabi-version", i64 256}

// GOTOS: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// GOTOS: !{i32 1, !"aarch64-elf-pauthabi-version", i64 512}

// TYPEINFO: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// TYPEINFO: !{i32 1, !"aarch64-elf-pauthabi-version", i64 1026}

// FPTRTYPE: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 268435458}
// FPTRTYPE: !{i32 1, !"aarch64-elf-pauthabi-version", i64 2050}

// BAREMETAL: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 1}
// BAREMETAL: !{i32 1, !"aarch64-elf-pauthabi-version", i64 72057594037927975}

// BAREMETAL-STRICT: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 1}
// BAREMETAL-STRICT: !{i32 1, !"aarch64-elf-pauthabi-version", i64 72057594037928231}

// BAREMETAL-STRICT-KEYS: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 1}
// BAREMETAL-STRICT-KEYS: !{i32 1, !"aarch64-elf-pauthabi-version", i64 72057594037928306}

// LINUX-PROFILE: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 2}
// LINUX-PROFILE: !{i32 1, !"aarch64-elf-pauthabi-version", i64 72057594037928487}

// CUSTOM-NOPROFILE: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 72057594037927936}
// CUSTOM-NOPROFILE: !{i32 1, !"aarch64-elf-pauthabi-version", i64 4095}

// CUSTOM-PROFILE: !{i32 1, !"aarch64-elf-pauthabi-platform", i64 -9223372036854775808}
// CUSTOM-PROFILE: !{i32 1, !"aarch64-elf-pauthabi-version", i64 268369959}

// PLATFORM-ERR: error: -mpauthabi-platform must be non-zero

// BAREMETAL-ERR: error: -mpauthabi-version signing-schema 0x1 is inconsistent with signing-schema derived from -fptrauth- options 0x100000000000027
void foo() {}
