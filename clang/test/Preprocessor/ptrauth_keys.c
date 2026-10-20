// RUN: %clang_cc1 -E %s -triple=aarch64 | FileCheck %s
// RUN: %clang_cc1 -E -fptrauth-global-code-key=ib -fptrauth-global-data-key=db %s -triple=aarch64 | FileCheck --check-prefix=CHECK-B %s
// RUN: %clang_cc1 -E -fptrauth-local-code-key=ia -fptrauth-local-data-key=da %s -triple=aarch64 | FileCheck --check-prefix=CHECK-A %s
// RUN: %clang_cc1 -E -fptrauth-global-code-key=ib -fptrauth-global-data-key=db -fptrauth-local-code-key=ia -fptrauth-local-data-key=da %s -triple=aarch64 | FileCheck --check-prefix=CHECK-INV %s
__PTRAUTH_KEY_GLOBAL_CODE
__PTRAUTH_KEY_LOCAL_CODE
__PTRAUTH_KEY_GLOBAL_DATA
__PTRAUTH_KEY_LOCAL_DATA

CHECK: ptrauth_key_asia
CHECK-NEXT: ptrauth_key_asib
CHECK-NEXT: ptrauth_key_asda
CHECK-NEXT: ptrauth_key_asdb

CHECK-B: ptrauth_key_asib
CHECK-B-NEXT: ptrauth_key_asib
CHECK-B-NEXT: ptrauth_key_asdb
CHECK-B-NEXT: ptrauth_key_asdb

CHECK-A: ptrauth_key_asia
CHECK-A-NEXT: ptrauth_key_asia
CHECK-A-NEXT: ptrauth_key_asda
CHECK-A-NEXT: ptrauth_key_asda

CHECK-INV: ptrauth_key_asib
CHECK-INV-NEXT: ptrauth_key_asia
CHECK-INV-NEXT: ptrauth_key_asdb
CHECK-INV-NEXT: ptrauth_key_asda

