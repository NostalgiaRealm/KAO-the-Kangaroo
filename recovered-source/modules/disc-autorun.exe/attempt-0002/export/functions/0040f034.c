/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f034 FUN_0040f034
 * Signature and identifiers may be inferred. Body: 0040f034-0040f104
 * Decompiler message: 
 */

void FUN_0040f034(undefined **param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_130;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined4 uStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  int local_110;
  undefined1 local_10c;
  byte local_108 [256];
  int local_8;
  
  puStack_11c = &stack0xfffffffc;
  local_8 = 0;
  puStack_120 = &LAB_0040f122;
  uStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_124;
  puStack_128 = (undefined1 *)0x40f05e;
  piVar1 = (int *)FUN_0040fc20(DAT_0047d620);
  puStack_12c = &LAB_0040f105;
  uStack_130 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_130;
  puStack_128 = &stack0xfffffffc;
  while( true ) {
    iVar3 = FUN_0040f8bc((int)piVar1,(int)param_1);
    if (iVar3 != -1) break;
    FUN_00402d90((int)param_1,local_108);
    FUN_00403d0c(&local_8,local_108);
    iVar3 = FUN_0040ee98(local_8);
    if (iVar3 != 0) {
      local_110 = local_8;
      local_10c = 0xb;
      uVar2 = FUN_0040b16c((int)&DAT_0040de00,'\x01',(undefined4 *)PTR_PTR_0047cca4,0,&local_110);
      FUN_0040359c(uVar2);
    }
    FUN_0040f704(piVar1,(int)param_1);
    if (param_1 == &PTR_FUN_0040e2f8) break;
    param_1 = (undefined **)FUN_00402dcc((int)param_1);
  }
  *in_FS_OFFSET = uStack_130;
  puStack_128 = &LAB_0040f10c;
  puStack_12c = (undefined1 *)0x40f104;
  FUN_0040fc84(DAT_0047d620);
  return;
}

