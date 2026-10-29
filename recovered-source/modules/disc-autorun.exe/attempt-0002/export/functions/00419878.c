/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419878 FUN_00419878
 * Signature and identifiers may be inferred. Body: 00419878-00419954
 * Decompiler message: 
 */

void FUN_00419878(int *param_1,char param_2)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined **ppuVar2;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 in_stack_ffffffd4;
  undefined4 in_stack_ffffffd8;
  undefined4 *local_14;
  undefined4 *local_10;
  undefined4 *local_c;
  undefined4 *local_8;
  
  uVar1 = 0;
  local_8 = (undefined4 *)0x0;
  local_c = (undefined4 *)0x0;
  local_10 = (undefined4 *)0x0;
  local_14 = (undefined4 *)0x0;
  if (param_2 != '\0') {
    puStack_30 = (undefined1 *)0x41988f;
    param_1 = (int *)FUN_00403144((int)param_1,param_2,0,in_stack_ffffffd4,in_stack_ffffffd8);
    uVar1 = extraout_ECX;
  }
  puStack_34 = &LAB_00419955;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = &stack0xfffffffc;
  FUN_00402e14(param_1,'\0',uVar1);
  uVar1 = 0;
  ppuVar2 = &PTR_FUN_00415efc;
  FUN_0040545c((undefined4 *)PTR_PTR_0047cc20,(int *)&local_8);
  FUN_004199f8(param_1,&DAT_00419984,local_8,ppuVar2,uVar1);
  uVar1 = 0;
  ppuVar2 = &PTR_FUN_00415efc;
  FUN_0040545c((undefined4 *)PTR_PTR_0047ca6c,(int *)&local_c);
  FUN_004199f8(param_1,&DAT_00419990,local_c,ppuVar2,uVar1);
  uVar1 = 0;
  ppuVar2 = &PTR_FUN_00416178;
  FUN_0040545c((undefined4 *)PTR_PTR_0047ca68,(int *)&local_10);
  FUN_004199f8(param_1,&DAT_0041999c,local_10,ppuVar2,uVar1);
  uVar1 = 0;
  ppuVar2 = &PTR_FUN_00416038;
  FUN_0040545c((undefined4 *)PTR_PTR_0047ca60,(int *)&local_14);
  FUN_004199f8(param_1,&LAB_004199a8,local_14,ppuVar2,uVar1);
  *in_FS_OFFSET = ppuVar2;
  FUN_00403b0c((int *)&local_14,4);
  return;
}

