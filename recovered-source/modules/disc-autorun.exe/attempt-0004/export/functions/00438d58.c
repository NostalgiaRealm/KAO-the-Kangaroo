/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438d58 FUN_00438d58
 * Signature and identifiers may be inferred. Body: 00438d58-00438db1
 * Decompiler message: 
 */

bool FUN_00438d58(void)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int in_stack_00000004;
  
  if (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x20) == 0) {
    iVar4 = FUN_0043824c(*(int **)(in_stack_00000004 + -8));
    return 0 < iVar4;
  }
  piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x20);
  uVar3 = FUN_00402fbc(piVar1,(int)&PTR_reviewed_launcher_00438a2c_00437ad4);
  if (((char)uVar3 != '\0') &&
     (cVar2 = FUN_00438c68(*(int **)(in_stack_00000004 + -8),piVar1), cVar2 != '\0')) {
    return false;
  }
  return true;
}

