// RUN: %clang_cc1 -triple x86_64-pc-windows-msvc -emit-llvm -o - %s | FileCheck %s

// A reference before the definition must preserve inherited inline linkage.
inline int early();
int useEarly() { return early(); }
int early() { return 1; }

// A definition may introduce inline after a non-inline declaration.
struct A {
  int value() const;
};
inline int A::value() const { return 2; }
int useValue(const A &a) { return a.value(); }

// CHECK-DAG: define linkonce_odr {{.*}}@"?early@@{{.*}} comdat
// CHECK-DAG: define linkonce_odr {{.*}}@"?value@A@@{{.*}} comdat
