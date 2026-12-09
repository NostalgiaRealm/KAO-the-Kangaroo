/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041726c reviewed_launcher_0041726c
 * Signature and identifiers may be inferred. Body: 0041726c-004172ed;00417312-00417321
 * Decompiler message: 
 */

void reviewed_launcher_0041726c(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x417287;
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00415964);
  if ((char)uVar1 != '\0') {
    puStack_14 = (undefined1 *)0x417297;
    FUN_00416a2c((int)param_1);
    puStack_18 = &LAB_0041730b;
    uStack_1c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_1c;
    puStack_20 = (undefined1 *)0x4172af;
    puStack_14 = &stack0xfffffffc;
    FUN_00416a2c((int)param_2);
    puStack_24 = &LAB_004172ee;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    puStack_20 = &stack0xfffffffc;
    FUN_0041650c(DAT_0047d69c,param_1,(undefined4 *)param_2[4]);
    FUN_00417454(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),(char)param_2[6]),extraout_ECX);
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_004172f5;
    puStack_24 = (undefined1 *)0x4172ed;
    FUN_00416a3c((int)param_2);
    return;
  }
  puStack_14 = (undefined1 *)0x41731d;
  FUN_0040fe70(param_1,param_2);
  return;
}

