/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040ef68 FUN_0040ef68
 * Signature and identifiers may be inferred. Body: 0040ef68-0040f020
 * Decompiler message: 
 */

void FUN_0040ef68(undefined4 *param_1,char *param_2)

{
  short *psVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  byte local_114 [256];
  char *local_14;
  undefined **local_10;
  int local_c;
  char *local_8;
  
  puStack_124 = &stack0xfffffffc;
  local_14 = (char *)0x0;
  puStack_128 = &LAB_0040f021;
  uStack_12c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_12c;
  local_8 = param_2;
  for (local_10 = (undefined **)FUN_00402d8c(param_1); local_10 != &PTR_FUN_0040e2f8;
      local_10 = (undefined **)FUN_00402dcc((int)local_10)) {
    psVar1 = (short *)FUN_0040ee20((int)local_10);
    if ((psVar1 != (short *)0x0) && (iVar3 = (int)*psVar1, -1 < iVar3 + -1)) {
      local_c = 0;
      do {
        FUN_00402d90(**(int **)(psVar1 + local_c * 2 + 1),local_114);
        FUN_00403d0c((int *)&local_14,local_114);
        uVar2 = FUN_00407f54(local_14,local_8);
        if ((char)uVar2 != '\0') goto LAB_0040f00b;
        local_c = local_c + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  FUN_0040ee98((int)local_8);
LAB_0040f00b:
  *in_FS_OFFSET = uStack_12c;
  puStack_124 = &LAB_0040f028;
  puStack_128 = (undefined1 *)0x40f020;
  FUN_00403ae8((int *)&local_14);
  return;
}

