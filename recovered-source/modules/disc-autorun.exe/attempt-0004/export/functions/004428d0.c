/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004428d0 FUN_004428d0
 * Signature and identifiers may be inferred. Body: 004428d0-004429d5
 * Decompiler message: 
 */

void FUN_004428d0(void)

{
  int *piVar1;
  int in_stack_00000004;
  
  piVar1 = (int *)(in_stack_00000004 + -4);
  FUN_00432394(*(int **)(*piVar1 + 4));
  FUN_0041fee0();
  if (0 < *(int *)(*piVar1 + 0x24)) {
    FUN_00432394(*(int **)(*piVar1 + 4));
    FUN_0041fee0();
  }
  if (0 < *(int *)(*piVar1 + 0x38)) {
    FUN_00432394(*(int **)(*piVar1 + 4));
    FUN_0041fee0();
  }
  if (0 < *(int *)(*piVar1 + 0x30)) {
    FUN_00432394(*(int **)(*piVar1 + 4));
    FUN_0041fee0();
  }
  FUN_004169e8(*(uint *)(*piVar1 + 0x28));
  FUN_00432394(*(int **)(*piVar1 + 4));
  FUN_0041fee0();
  return;
}

