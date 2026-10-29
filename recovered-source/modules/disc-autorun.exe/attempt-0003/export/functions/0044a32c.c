/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044a32c FUN_0044a32c
 * Signature and identifiers may be inferred. Body: 0044a32c-0044a369;0044a380-0044a3a8
 * Decompiler message: 
 */

void FUN_0044a32c(int param_1,int param_2,undefined4 *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x44a33f;
  piVar1 = (int *)(**(code **)(param_2 + -0xc))();
  *param_3 = piVar1;
  puStack_1c = &LAB_0044a36a;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = &stack0xfffffffc;
  (**(code **)(*piVar1 + 0x2c))(piVar1,0xffffffff,param_1);
  *in_FS_OFFSET = uStack_20;
  if (*(int *)(param_1 + 0x38) == 0) {
    puStack_18 = (undefined1 *)0x44a393;
    uVar2 = FUN_00402fbc(piVar1,(int)&PTR_reviewed_launcher_00432eb8_00440848);
    if ((char)uVar2 != '\0') {
      puStack_18 = (undefined1 *)0x44a3a0;
      FUN_00432370(piVar1);
      *(int **)(param_1 + 0x38) = piVar1;
    }
  }
  return;
}

