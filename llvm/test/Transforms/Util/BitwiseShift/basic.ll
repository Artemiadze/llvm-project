; RUN: opt -passes=test2 -S %s | FileCheck %s

define i32 @mul_by_8(i32 %x) {
; CHECK-LABEL: define i32 @mul_by_8(
; CHECK: %r.shl = shl i32 %x, 3
; CHECK: ret i32 %r.shl
entry:
  %r = mul i32 %x, 8
  ret i32 %r
}

define i32 @mul_by_4_left_const(i32 %x) {
; CHECK-LABEL: define i32 @mul_by_4_left_const(
; CHECK: %r.shl = shl i32 %x, 2
; CHECK: ret i32 %r.shl
entry:
  %r = mul i32 4, %x
  ret i32 %r
}

define i32 @mul_by_6(i32 %x) {
; CHECK-LABEL: define i32 @mul_by_6(
; CHECK: %r = mul i32 %x, 6
; CHECK: ret i32 %r
entry:
  %r = mul i32 %x, 6
  ret i32 %r
}

define i32 @mul_by_1(i32 %x) {
; CHECK-LABEL: define i32 @mul_by_1(
; CHECK: %r.shl = shl i32 %x, 0
; CHECK: ret i32 %r.shl
entry:
  %r = mul i32 %x, 1
  ret i32 %r
}