/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402dc9 thunk_FUN_004349f0
 * Signature and identifiers may be inferred. Body: 00402dc9-00402dcd
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004349f0(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  
  thunk_FUN_00431d90();
  puVar2 = &DAT_00566028;
  for (iVar3 = 0x16; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_00525c90;
  for (iVar3 = 0x16; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_0057d768 = 0;
  DAT_0057d76c = 0;
  DAT_0057d774 = 0;
  _DAT_005261a8 = 0;
  DAT_0052586c = 100;
  DAT_00525c8c = 0;
  DAT_0057d770 = 0;
  DAT_0057d778 = 0;
  DAT_005261ac = 0;
  thunk_FUN_00430770();
  DAT_00526214 = thunk_FUN_0049a540(DAT_006357a0 << 4,0x2f0,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  uVar4 = 0;
  if (DAT_006357a0 != 0) {
    puVar2 = (undefined4 *)(DAT_00526214 + 4);
    do {
      puVar2[2] = 0;
      puVar2[-1] = 1;
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2 = puVar2 + 4;
      uVar4 = uVar4 + 1;
    } while (uVar4 < DAT_006357a0);
  }
  DAT_00526218 = thunk_FUN_0049a380(DAT_005a95a8 * 4,0x1c9,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  iVar3 = 0;
  if (0 < DAT_005a95a8) {
    puVar2 = &DAT_0057fe84;
    do {
      uVar1 = *puVar2;
      puVar2 = puVar2 + 0x23;
      *(undefined4 *)(DAT_00526218 + iVar3 * 4) = uVar1;
      iVar3 = iVar3 + 1;
    } while (iVar3 < DAT_005a95a8);
  }
  puVar2 = &DAT_00525064;
  for (iVar3 = 0x200; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0xffffffff;
    puVar2 = puVar2 + 1;
  }
  uVar4 = 0;
  puVar2 = &DAT_00525c90;
  for (iVar3 = 0x16; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  _DAT_00525058 = 0;
  _DAT_00525864 = 0;
  _DAT_0052505c = 0;
  _DAT_00525868 = 0;
  _DAT_00525060 = 0;
  if (DAT_0063578c != 0) {
    iVar3 = 0;
    do {
      uVar4 = uVar4 + 1;
      *(undefined1 *)(iVar3 + 0x29 + DAT_00635790) = 1;
      iVar3 = iVar3 + 0x30;
    } while (uVar4 < DAT_0063578c);
  }
  _DAT_00525048 = 0;
  _DAT_005261a8 = 0;
  _DAT_0052504c = 0;
  DAT_005261ac = 0;
  _DAT_00525050 = 0;
  _DAT_00525cf0 = 0;
  _DAT_00525c74 = 0;
  DAT_00525cf4 = 0;
  _DAT_00525c78 = 0;
  _DAT_00525c80 = 0;
  _DAT_00525c7c = 0;
  DAT_004d2d48 = DAT_005261e8;
  _DAT_00525c84 = 0;
  puVar2 = &DAT_00525874;
  for (iVar3 = 0x100; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  _DAT_00525c88 = 0;
  _DAT_00525ce8 = 0;
  DAT_00526200 = 0;
  DAT_005261f4 = 0x34;
  DAT_00525cec = 0;
  return;
}

