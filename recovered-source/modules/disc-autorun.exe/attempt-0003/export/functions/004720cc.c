/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004720cc reviewed_launcher_004720cc
 * Signature and identifiers may be inferred. Body: 004720cc-004721d1;00472214-00472235
 * Decompiler message: 
 */

void reviewed_launcher_004720cc(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int extraout_ECX;
  undefined4 extraout_EDX;
  undefined *unaff_EBX;
  undefined *unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined *puVar3;
  char *pcVar4;
  undefined *puVar5;
  undefined4 uStack_40;
  undefined *puStack_3c;
  undefined1 *puStack_38;
  undefined *puStack_34;
  undefined4 uStack_30;
  char *pcStack_2c;
  undefined4 uStack_28;
  undefined *puStack_24;
  undefined *puStack_20;
  undefined1 *puStack_1c;
  uint *puStack_c;
  uint *puStack_8;
  
  puStack_1c = &stack0xfffffffc;
  iVar2 = 5;
  do {
    puStack_8 = (uint *)0x0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  puStack_20 = &UNK_00472236;
  puStack_24 = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_24;
  uStack_28 = 0x4720fb;
  FUN_00459094(0x47224c,&puStack_8);
  uStack_28 = 0x472105;
  FUN_0042c2ec((int)param_1,puStack_8);
  uStack_28 = 0x472112;
  FUN_00459094(0x47225c,&puStack_c);
  uStack_28 = 0x472120;
  FUN_0042c2ec(param_1[0xb4],puStack_c);
  uStack_28 = 0x47212f;
  FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&stack0xffffffe8);
  uStack_28 = 0x47213a;
  FUN_00408584(unaff_EDI,(int *)&stack0xffffffec);
  pcStack_2c = "data\\READ_ME_";
  uStack_30 = *(undefined4 *)PTR_DAT_0047caa8;
  puStack_34 = &UNK_00472284;
  puStack_38 = (undefined1 *)0x47215b;
  FUN_00403e28((int *)&stack0xfffffff0,4);
  puStack_38 = (undefined1 *)0x472163;
  uVar1 = FUN_004084b4(unaff_EBX);
  if ((char)uVar1 == '\0') {
    puStack_38 = (undefined1 *)0x47221b;
    FUN_00447120(param_1,extraout_EDX,extraout_ECX);
  }
  else {
    puStack_3c = &UNK_004721d2;
    uStack_40 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_40;
    puStack_38 = &stack0xfffffffc;
    FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_24);
    FUN_00408584(puStack_24,(int *)&puStack_20);
    pcVar4 = "data\\READ_ME_";
    uVar1 = *(undefined4 *)PTR_DAT_0047caa8;
    puVar3 = &UNK_00472284;
    puVar5 = puStack_20;
    FUN_00403e28((int *)&puStack_1c,4);
    iVar2 = **(int **)(param_1[0xb5] + 0x230);
    (**(code **)(iVar2 + 0x58))
              (*(int **)(param_1[0xb5] + 0x230),puStack_1c,iVar2,puVar3,uVar1,pcVar4,puVar5);
    *in_FS_OFFSET = uStack_40;
  }
  *in_FS_OFFSET = puStack_34;
  pcStack_2c = &UNK_0047223d;
  uStack_30 = 0x472235;
  FUN_00403b0c((int *)&pcStack_2c,10);
  return;
}

