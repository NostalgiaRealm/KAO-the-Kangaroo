/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0047623c reviewed_launcher_0047623c
 * Signature and identifiers may be inferred. Body: 0047623c-00476723
 * Decompiler message: 
 */

void reviewed_launcher_0047623c(int param_1,char param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 *puStack_230;
  undefined4 *puStack_22c;
  undefined4 *puStack_228;
  undefined4 *puStack_224;
  undefined4 *puStack_220;
  undefined4 *puStack_21c;
  undefined4 *puStack_218;
  undefined4 *puStack_214;
  undefined4 *puStack_210;
  undefined4 *puStack_20c;
  undefined4 *puStack_208;
  undefined4 *puStack_204;
  undefined4 *puStack_200;
  undefined4 *puStack_1fc;
  undefined4 *puStack_1f8;
  int iStack_1f4;
  undefined *puStack_1f0;
  int iStack_1ec;
  undefined *puStack_1e8;
  int iStack_1e4;
  undefined *puStack_1e0;
  int iStack_1dc;
  undefined4 auStack_1d8 [101];
  undefined4 uStack_44;
  undefined *puStack_40;
  undefined *puStack_3c;
  undefined1 *puStack_38;
  undefined *puStack_34;
  undefined *puStack_30;
  undefined *puStack_2c;
  undefined4 uStack_28;
  undefined *puStack_24;
  undefined1 *puStack_20;
  char *pcStack_c;
  undefined *puStack_8;
  
  puStack_20 = &stack0xfffffffc;
  iVar3 = 0x45;
  do {
    puStack_8 = (undefined *)0x0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  puStack_24 = &UNK_00476724;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iStack_1dc = param_1;
  puVar1 = &stack0xfffffffc;
  if (*(int *)PTR_DAT_0047cb24 != 0) {
    puStack_2c = (undefined *)0x476292;
    FUN_00403db4((int *)&puStack_1e0,*(undefined4 **)PTR_DAT_0047cb24,(undefined4 *)&UNK_0047673c);
    puStack_2c = (undefined *)0x47629d;
    uVar2 = FUN_004084b4(puStack_1e0);
    puVar1 = puStack_20;
    if ((char)uVar2 != '\0') {
      puStack_2c = (undefined *)0x4762b6;
      FUN_00403db4((int *)&pcStack_c,*(undefined4 **)PTR_DAT_0047cb24,(undefined4 *)&UNK_0047673c);
      goto LAB_004762f8;
    }
  }
  puStack_20 = puVar1;
  puStack_2c = (undefined *)0x4762ca;
  FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_1e8);
  puStack_2c = (undefined *)0x4762db;
  FUN_00408584(puStack_1e8,&iStack_1e4);
  puStack_2c = (undefined *)iStack_1e4;
  puStack_30 = &UNK_0047674c;
  puStack_34 = &UNK_0047673c;
  puStack_38 = (undefined1 *)0x4762f8;
  FUN_00403e28((int *)&pcStack_c,3);
LAB_004762f8:
  if (param_2 != '\0') {
    puStack_38 = (undefined1 *)0x47630e;
    FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_1f0);
    puStack_38 = (undefined1 *)0x47631f;
    FUN_00408584(puStack_1f0,&iStack_1ec);
    puStack_38 = (undefined1 *)iStack_1ec;
    puStack_3c = &UNK_0047674c;
    puStack_40 = &UNK_0047673c;
    uStack_44 = 0x47633c;
    FUN_00403e28((int *)&pcStack_c,3);
  }
  puStack_38 = (undefined1 *)0x47634a;
  FUN_0040578e(auStack_1d8,pcStack_c);
  puStack_38 = (undefined1 *)0x476355;
  FUN_00405a0f((undefined *)auStack_1d8);
  puStack_38 = (undefined1 *)0x47635a;
  FUN_004027d4();
  puStack_3c = (undefined *)0x47636b;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("Gamma",&iStack_1f4);
  puStack_38 = (undefined1 *)0x47637a;
  FUN_00403b80((int *)&puStack_8,iStack_1f4);
  if (puStack_8 == (undefined *)0x0) {
    puStack_38 = (undefined1 *)0x47638d;
    FUN_00403b80((int *)&puStack_8,0x47676c);
  }
  *PTR_DAT_0047cda4 = 0x2e;
  puStack_38 = (undefined1 *)0x47639d;
  FUN_00408f84(puStack_8);
  puStack_38 = (undefined1 *)0x4763a8;
  uVar2 = FUN_00402960();
  puStack_38 = (undefined1 *)0x4763b7;
  func_0x00456ae8(*(undefined4 *)(iStack_1dc + 0x2f8),uVar2);
  puStack_3c = (undefined *)0x4763c8;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("MusicVolume",&puStack_1f8);
  puStack_38 = (undefined1 *)0x4763d9;
  FUN_00403b3c(&DAT_0048e62c,puStack_1f8);
  if (DAT_0048e62c == 0) {
    puStack_38 = (undefined1 *)0x4763f1;
    FUN_00403b3c(&DAT_0048e62c,(undefined4 *)&UNK_0047676c);
  }
  puStack_3c = (undefined *)0x476402;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4(&UNK_00476790,&puStack_1fc);
  puStack_38 = (undefined1 *)0x476410;
  FUN_00403b3c((int *)&DAT_0047d8f4,puStack_1fc);
  puStack_3c = (undefined *)0x476421;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("KeyBACK",&puStack_200);
  puStack_38 = (undefined1 *)0x476430;
  FUN_00403b3c((int *)&DAT_0047d8f8,puStack_200);
  puStack_3c = (undefined *)0x476441;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4(&UNK_004767b0,&puStack_204);
  puStack_38 = (undefined1 *)0x476450;
  FUN_00403b3c((int *)&DAT_0047d8fc,puStack_204);
  puStack_3c = (undefined *)0x476461;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4(&UNK_004767c0,&puStack_208);
  puStack_38 = (undefined1 *)0x476470;
  FUN_00403b3c((int *)&DAT_0047d900,puStack_208);
  puStack_3c = (undefined *)0x476481;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4(&UNK_004767d0,&puStack_20c);
  puStack_38 = (undefined1 *)0x476490;
  FUN_00403b3c((int *)&DAT_0047d904,puStack_20c);
  puStack_3c = (undefined *)0x4764a1;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("KeyDROP",&puStack_210);
  puStack_38 = (undefined1 *)0x4764b0;
  FUN_00403b3c((int *)&DAT_0047d908,puStack_210);
  puStack_3c = (undefined *)0x4764c1;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("KeyLOOK",&puStack_214);
  puStack_38 = (undefined1 *)0x4764d0;
  FUN_00403b3c((int *)&DAT_0047d90c,puStack_214);
  puStack_3c = (undefined *)0x4764e1;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("KeyFIRE1",&puStack_218);
  puStack_38 = (undefined1 *)0x4764f0;
  FUN_00403b3c((int *)&DAT_0047d910,puStack_218);
  puStack_3c = (undefined *)0x476501;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("KeyFIRE2",&puStack_21c);
  puStack_38 = (undefined1 *)0x476510;
  FUN_00403b3c((int *)&DAT_0047d914,puStack_21c);
  puStack_3c = (undefined *)0x476521;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("KeyFIRE3",&puStack_220);
  puStack_38 = (undefined1 *)0x476530;
  FUN_00403b3c((int *)&DAT_0047d918,puStack_220);
  puStack_3c = (undefined *)0x476541;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("KeySTRL",&puStack_224);
  puStack_38 = (undefined1 *)0x476550;
  FUN_00403b3c((int *)&DAT_0047d91c,puStack_224);
  puStack_3c = (undefined *)0x476561;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4(&UNK_0047684c,&puStack_228);
  puStack_38 = (undefined1 *)0x476570;
  FUN_00403b3c((int *)&DAT_0047d920,puStack_228);
  puStack_3c = (undefined *)0x476581;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4(&UNK_0047685c,&puStack_22c);
  puStack_38 = (undefined1 *)0x476590;
  FUN_00403b3c((int *)&DAT_0047d924,puStack_22c);
  puStack_3c = (undefined *)0x4765a1;
  puStack_38 = &stack0xfffffffc;
  func_0x00475bd4("KeyHOME",&puStack_230);
  puStack_38 = (undefined1 *)0x4765b0;
  FUN_00403b3c((int *)&DAT_0047d928,puStack_230);
  puStack_38 = (undefined1 *)0x4765bf;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x32c),DAT_0047d8f4);
  puStack_38 = (undefined1 *)0x4765cf;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x330),DAT_0047d8f8);
  puStack_38 = (undefined1 *)0x4765df;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x334),DAT_0047d8fc);
  puStack_38 = (undefined1 *)0x4765ef;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x338),DAT_0047d900);
  puStack_38 = (undefined1 *)0x4765ff;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x33c),DAT_0047d904);
  puStack_38 = (undefined1 *)0x47660f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x340),DAT_0047d908);
  puStack_38 = (undefined1 *)0x47661f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x344),DAT_0047d90c);
  puStack_38 = (undefined1 *)0x47662f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x348),DAT_0047d910);
  puStack_38 = (undefined1 *)0x47663f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x34c),DAT_0047d914);
  puStack_38 = (undefined1 *)0x47664f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x350),DAT_0047d918);
  puStack_38 = (undefined1 *)0x47665f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x354),DAT_0047d91c);
  puStack_38 = (undefined1 *)0x47666f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x358),DAT_0047d920);
  puStack_38 = (undefined1 *)0x47667f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x35c),DAT_0047d924);
  puStack_38 = (undefined1 *)0x47668f;
  FUN_0042c2ec(*(int *)(iStack_1dc + 0x360),DAT_0047d928);
  puStack_38 = (undefined1 *)0x47669a;
  FUN_00405830((undefined *)auStack_1d8);
  puStack_38 = (undefined1 *)0x47669f;
  FUN_004027d4();
  if (((((DAT_0047d8f4 == (uint *)0x0) || (DAT_0047d8f8 == (uint *)0x0)) ||
       (DAT_0047d8fc == (uint *)0x0)) ||
      ((((DAT_0047d900 == (uint *)0x0 || (DAT_0047d904 == (uint *)0x0)) ||
        ((DAT_0047d908 == (uint *)0x0 ||
         ((DAT_0047d90c == (uint *)0x0 || (DAT_0047d910 == (uint *)0x0)))))) ||
       (DAT_0047d914 == (uint *)0x0)))) ||
     ((((DAT_0047d918 == (uint *)0x0 || (DAT_0047d91c == (uint *)0x0)) ||
       (DAT_0047d920 == (uint *)0x0)) ||
      ((DAT_0047d924 == (uint *)0x0 || (DAT_0047d928 == (uint *)0x0)))))) {
    puStack_3c = (undefined *)0x4766f8;
    puStack_38 = &stack0xfffffffc;
    func_0x00475d28();
  }
  *in_FS_OFFSET = puStack_34;
  puStack_2c = &UNK_0047672b;
  puStack_30 = (undefined *)0x476716;
  FUN_00403b0c((int *)&puStack_230,0x15);
  puStack_30 = (undefined *)0x476723;
  FUN_00403b0c((int *)&pcStack_c,2);
  return;
}

