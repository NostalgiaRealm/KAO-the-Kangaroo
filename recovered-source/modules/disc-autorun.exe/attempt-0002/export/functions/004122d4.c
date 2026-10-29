/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004122d4 FUN_004122d4
 * Signature and identifiers may be inferred. Body: 004122d4-004123ca;004123d2-004123e7
 * Decompiler message: 
 */

void FUN_004122d4(int *param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  char *local_c;
  int *local_8;
  
  puStack_20 = &stack0xfffffffc;
  puStack_2c = &stack0xfffffffc;
  local_c = (char *)0x0;
  puStack_24 = &LAB_004123e8;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iVar5 = param_1[0xc];
  local_8 = param_1;
  if (iVar5 == 0) {
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_004123ef;
    puStack_24 = (undefined1 *)0x4123e7;
    FUN_00403ae8((int *)&local_c);
    return;
  }
  puStack_30 = &LAB_004123cb;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_10 = *(int *)(iVar5 + 8);
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    puStack_20 = &stack0xfffffffc;
    do {
      iVar2 = FUN_0040f860((undefined4 *)local_8[0xc],iVar5);
      FUN_00403b80((int *)&local_c,*(int *)(iVar2 + 0x14));
      (**(code **)(*local_8 + 0x20))(local_8,&local_c);
      iVar3 = FUN_00411bd0(*(int *)(iVar2 + 8),local_c);
      iVar4 = FUN_0040f860((undefined4 *)local_8[0xc],iVar5);
      FUN_00412258(iVar4);
      if (iVar3 == 0) {
        bVar1 = FUN_00411b88(iVar2);
        if (!bVar1) goto LAB_0041239e;
        iVar2 = FUN_0040f860((undefined4 *)local_8[0xc],iVar5);
        FUN_0040fb98(DAT_0047d62c,iVar2);
        FUN_0040f9ac((int *)local_8[0xc],iVar5,0);
      }
      else {
LAB_0041239e:
        FUN_0040d770(*(int **)(iVar2 + 4),*(undefined4 **)(iVar2 + 0xc),iVar3);
      }
      iVar5 = iVar5 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = (undefined1 *)0x4123d2;
  puStack_30 = (undefined1 *)0x4123ca;
  FUN_00412418((int)local_8);
  return;
}

