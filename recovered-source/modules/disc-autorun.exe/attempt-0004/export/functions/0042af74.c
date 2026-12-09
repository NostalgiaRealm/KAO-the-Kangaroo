/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042af74 FUN_0042af74
 * Signature and identifiers may be inferred. Body: 0042af74-0042aff8;0042b000-0042b019
 * Decompiler message: 
 */

void FUN_0042af74(int *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (param_1[0x16] == 0) {
    puStack_10 = (undefined1 *)0x42af8d;
    FUN_00417fa0();
  }
  else {
    if (param_1[0x17] == 0) {
      puStack_10 = (undefined1 *)0x42afa5;
      piVar1 = (int *)FUN_0040fc20(DAT_0047d788);
      puStack_14 = &LAB_0042aff9;
      uStack_18 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_18;
      puStack_10 = &stack0xfffffffc;
      if (3 < piVar1[2]) {
        puStack_10 = &stack0xfffffffc;
        FUN_0042ade0();
      }
      iVar2 = (**(code **)(*(int *)param_1[0x16] + 0x44))((int *)param_1[0x16],param_1 + 0x18);
      param_1[0x17] = iVar2;
      FUN_0040f704(piVar1,(int)param_1);
      *in_FS_OFFSET = uStack_18;
      puStack_10 = (undefined1 *)0x42b000;
      puStack_14 = (undefined1 *)0x42aff8;
      FUN_0040fc84(DAT_0047d788);
      return;
    }
    puStack_10 = (undefined1 *)0x42b00e;
    FUN_00417fa4(param_1,param_1[0x17]);
    puStack_10 = (undefined1 *)0x42b016;
    FUN_0042b068((int)param_1);
  }
  return;
}

