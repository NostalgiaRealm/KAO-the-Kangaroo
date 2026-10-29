/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00472ec8 reviewed_launcher_00472ec8
 * Signature and identifiers may be inferred. Body: 00472ec8-0047311c
 * Decompiler message: 
 */

void reviewed_launcher_00472ec8(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined *unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined *puStack_44;
  uint *puStack_40;
  char *pcStack_3c;
  undefined *puStack_38;
  undefined4 *puStack_34;
  undefined *puStack_30;
  uint *puStack_2c;
  undefined *puStack_28;
  undefined *puStack_24;
  uint *puStack_20;
  undefined *puStack_1c;
  undefined *puStack_18;
  undefined4 *puStack_14;
  uint *puStack_c;
  undefined *puStack_8;
  
  puStack_14 = (undefined4 *)&stack0xfffffffc;
  iVar2 = 8;
  do {
    puStack_8 = (undefined *)0x0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  puStack_18 = &UNK_0047311d;
  puStack_1c = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_1c;
  DAT_0047d8e4 = '\0';
  puStack_20 = (uint *)0x472ef9;
  FUN_00403ae8(&DAT_0047d8ec);
  puStack_20 = (uint *)0x472f06;
  func_0x0044d36c(*(undefined4 *)(param_1 + 0x2e0),1);
  if (*(char *)(*(int *)PTR_DAT_0047cc8c + 0x8c) == '\0') {
    puStack_20 = (uint *)0x472f21;
    FUN_00473620();
    if ((DAT_0047d8e0 == (undefined4 *)0x0) && (DAT_0047d8e4 != '\x01')) {
      puStack_20 = (uint *)0x473027;
      FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_30);
      puStack_20 = (uint *)0x473032;
      FUN_00408584(puStack_30,(int *)&puStack_2c);
      puStack_20 = puStack_2c;
      puStack_24 = &UNK_00473134;
      puStack_28 = *(undefined **)PTR_DAT_0047caa8;
      puStack_2c = (uint *)0x4731a0;
      puStack_30 = (undefined *)0x473053;
      FUN_00403e28((int *)&puStack_28,4);
      puStack_30 = (undefined *)0x47305b;
      uVar1 = FUN_004084b4(puStack_28);
      if ((char)uVar1 == '\0') {
        puStack_30 = (undefined *)0x4730b7;
        FUN_00459094(0x473158,&puStack_44);
        puStack_30 = puStack_44;
        puStack_34 = (undefined4 *)&UNK_00473170;
        puStack_38 = *(undefined **)PTR_DAT_0047caa8;
        pcStack_3c = "_disabled";
        puStack_40 = (uint *)&UNK_00473190;
        puStack_44 = (undefined *)0x4730dd;
        FUN_00403e28((int *)&puStack_40,5);
        puStack_44 = (undefined *)0x4730e5;
        FUN_0044e604(puStack_40);
        puStack_44 = (undefined *)0x4730f1;
        FUN_0044a460();
      }
      else {
        puStack_30 = (undefined *)0x47306e;
        FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&pcStack_3c);
        puStack_30 = (undefined *)0x473079;
        FUN_00408584(pcStack_3c,(int *)&puStack_38);
        puStack_30 = puStack_38;
        puStack_34 = (undefined4 *)&UNK_00473134;
        puStack_38 = *(undefined **)PTR_DAT_0047caa8;
        pcStack_3c = "_disabled.ini";
        puStack_40 = (uint *)0x47309a;
        FUN_00403e28((int *)&puStack_34,4);
        puStack_40 = (uint *)0x4730a8;
        FUN_0046e5a0(*(int **)(param_1 + 0x2d0),puStack_34);
      }
    }
    else {
      puStack_20 = (uint *)0x472f46;
      FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&stack0xfffffff0);
      puStack_20 = (uint *)0x472f51;
      FUN_00408584(unaff_EBX,(int *)&puStack_c);
      puStack_20 = puStack_c;
      puStack_24 = &UNK_00473134;
      puStack_28 = *(undefined **)PTR_DAT_0047caa8;
      puStack_2c = (uint *)0x473144;
      puStack_30 = (undefined *)0x472f72;
      FUN_00403e28((int *)&puStack_8,4);
      puStack_30 = (undefined *)0x472f7a;
      uVar1 = FUN_004084b4(puStack_8);
      if ((char)uVar1 == '\0') {
        puStack_30 = (undefined *)0x472fd9;
        FUN_00459094(0x473158,&puStack_24);
        puStack_30 = puStack_24;
        puStack_34 = (undefined4 *)&UNK_00473170;
        puStack_38 = *(undefined **)PTR_DAT_0047caa8;
        pcStack_3c = "_play";
        puStack_40 = (uint *)&UNK_00473190;
        puStack_44 = (undefined *)0x472fff;
        FUN_00403e28((int *)&puStack_20,5);
        puStack_44 = (undefined *)0x473007;
        FUN_0044e604(puStack_20);
        puStack_44 = (undefined *)0x473013;
        FUN_0044a460();
      }
      else {
        puStack_30 = (undefined *)0x472f8d;
        FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_1c);
        puStack_30 = (undefined *)0x472f98;
        FUN_00408584(puStack_1c,(int *)&puStack_18);
        puStack_30 = puStack_18;
        puStack_34 = (undefined4 *)&UNK_00473134;
        puStack_38 = *(undefined **)PTR_DAT_0047caa8;
        pcStack_3c = "_play.ini";
        puStack_40 = (uint *)0x472fb9;
        FUN_00403e28((int *)&puStack_14,4);
        puStack_40 = (uint *)0x472fc7;
        FUN_0046e5a0(*(int **)(param_1 + 0x2d0),puStack_14);
      }
    }
    puStack_20 = (uint *)0x473102;
    FUN_00403b3c((int *)(param_1 + 0x2e4),DAT_0047d8e0);
  }
  *in_FS_OFFSET = puStack_1c;
  puStack_14 = (undefined4 *)&UNK_00473124;
  puStack_18 = (undefined *)0x47311c;
  FUN_00403b0c((int *)&puStack_44,0x10);
  return;
}

