/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045630c reviewed_launcher_0045630c
 * Signature and identifiers may be inferred. Body: 0045630c-004563c1;004563df-00456428
 * Decompiler message: 
 */

void reviewed_launcher_0045630c(int *param_1,int param_2)

{
  char cVar1;
  int *piVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined *puStack_20;
  undefined1 *puStack_1c;
  uint *puStack_c;
  int *piStack_8;
  
  puStack_1c = &stack0xfffffffc;
  puStack_c = (uint *)0x0;
  puStack_20 = &UNK_00456446;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  *(undefined4 *)(param_2 + 0xc) = 0;
  puStack_28 = (undefined1 *)0x456341;
  piStack_8 = param_1;
  iVar4 = reviewed_launcher_00455678(&PTR_reviewed_launcher_00432eb8_00451e60,1,param_1);
  piStack_8[0x92] = iVar4;
  puStack_2c = &UNK_00456429;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_38 = &UNK_004563c2;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  piVar2 = *(int **)(*(int *)(param_2 + 4) + 0x38);
  puStack_34 = &stack0xfffffffc;
  puStack_28 = &stack0xfffffffc;
  uVar5 = FUN_00402fbc(piVar2,(int)&PTR_reviewed_launcher_00432eb8_00440564);
  if ((char)uVar5 != '\0') {
    FUN_0042c2bc((int)piVar2,(int *)&puStack_c);
    FUN_0042c2ec(iVar4,puStack_c);
  }
  FUN_00455840((int *)piStack_8[0x92],piStack_8);
  FUN_00403020(piVar2,piStack_8,*(int *)(param_2 + 4) + 0x44);
  puVar3 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  cVar1 = *(char *)((int)piVar2 + 0x47);
  puStack_34 = (undefined1 *)0x4563f2;
  func_0x0045594c(piStack_8[0x92],
                  CONCAT31((int3)(CONCAT22((short)((uint)iVar4 >> 0x10),0xffd1) >> 8),cVar1),puVar3)
  ;
  uVar5 = extraout_ECX;
  uVar6 = extraout_EDX;
  if (cVar1 != '\0') {
    puStack_34 = (undefined1 *)0x456407;
    FUN_00456124(piStack_8,(int *)piStack_8[0x92]);
    uVar5 = extraout_ECX_00;
    uVar6 = extraout_EDX_00;
  }
  puStack_34 = (undefined1 *)0x456410;
  FUN_0042b8d4(piVar2,CONCAT31((int3)((uint)uVar6 >> 8),5),uVar5);
  *in_FS_OFFSET = uStack_30;
  piStack_8[0x92] = 0;
  return;
}

