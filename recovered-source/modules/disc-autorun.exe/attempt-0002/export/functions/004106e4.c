/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004106e4 FUN_004106e4
 * Signature and identifiers may be inferred. Body: 004106e4-0041078a
 * Decompiler message: 
 */

void FUN_004106e4(int *param_1,undefined *param_2)

{
  int iVar1;
  PCNZCH pCVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined *local_18;
  undefined *local_14;
  int local_10;
  undefined *local_c;
  int *local_8;
  
  puStack_24 = &stack0xfffffffc;
  local_18 = (undefined *)0x0;
  local_14 = (undefined *)0x0;
  puStack_28 = &LAB_0041078b;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  local_c = param_2;
  local_8 = param_1;
  iVar1 = (**(code **)(*param_1 + 0x14))();
  if (-1 < iVar1 + -1) {
    local_10 = 0;
    do {
      (**(code **)(*local_8 + 0xc))(local_8,local_10,&local_14);
      pCVar2 = FUN_0040bb24(&DAT_004107a4,local_14);
      if (pCVar2 != (PCNZCH)0x0) {
        FUN_00403f70((int)local_14,1,(uint)(pCVar2 + -1),(int *)&local_18);
        iVar3 = FUN_00407fe4(local_18,local_c);
        if (iVar3 == 0) goto LAB_00410770;
      }
      local_10 = local_10 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  local_10 = -1;
LAB_00410770:
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00410792;
  puStack_28 = (undefined1 *)0x41078a;
  FUN_00403b0c((int *)&local_18,2);
  return;
}

