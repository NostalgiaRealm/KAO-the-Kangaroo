/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041db50 FUN_0041db50
 * Signature and identifiers may be inferred. Body: 0041db50-0041dbdc;0041dbf4-0041dc00
 * Decompiler message: 
 */

void FUN_0041db50(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  HICON pHVar3;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_e;
  int *local_8;
  
  iVar1 = *(int *)(param_1 + 0x20);
  if (*(int *)(iVar1 + 0xc) == 0) {
    if (*(int *)(iVar1 + 8) == 0) {
      puStack_20 = (undefined1 *)0x41db73;
      FUN_00418208();
      param_3 = extraout_ECX;
    }
    puStack_20 = (undefined1 *)0x41db7f;
    local_8 = (int *)FUN_00402e14((int *)&PTR_reviewed_launcher_004117c4_0040e794,'\x01',param_3);
    puStack_24 = &LAB_0041dbdd;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    puStack_20 = &stack0xfffffffc;
    iVar2 = FUN_0041da9c(param_1);
    if (iVar2 == DAT_0047d664) {
      FUN_00402abc(&local_e,6,0);
      FUN_0041140c(local_8,&local_e,6);
    }
    else {
      pHVar3 = (HICON)FUN_0041da9c(param_1);
      FUN_004192a0(local_8,pHVar3,'\0');
    }
    *in_FS_OFFSET = uStack_28;
    *(int **)(iVar1 + 0xc) = local_8;
  }
  return;
}

