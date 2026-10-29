/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040143d thunk_FUN_00434190
 * Signature and identifiers may be inferred. Body: 0040143d-00401441
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00434190(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  
  thunk_FUN_0042ebd0(s____________recording__begin___s__004d0684,param_1);
  DAT_005261ec = thunk_FUN_0049a380(0x100000,0x4d2,s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  puVar2 = &DAT_005261b8;
  for (iVar3 = 0xd; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_005261f4 = 0;
  _strncpy((char *)&DAT_005261b8,(char *)&DAT_004d0678,8);
  _strncpy(&DAT_005261c8,&DAT_0055a888,0x20);
  DAT_005261c4 = 0;
  DAT_005261e8 = DAT_004d2d48;
  DAT_005261c0 = 4;
  DAT_005261b0 = thunk_FUN_0049af10(param_1,1,0x4dd,s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  thunk_FUN_0049aa00(&DAT_005261b8,0x34,DAT_005261b0,0x4de,
                     s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  _DAT_00526208 = 0;
  DAT_005261f8 = 1;
  DAT_00525054 = 0;
  DAT_00525870 = 0;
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
  DAT_0057d774 = 0;
  DAT_0057d768 = 0;
  _DAT_005261a8 = 0;
  DAT_0057d76c = 0;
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
  DAT_0052621c = thunk_FUN_0049a380(DAT_0063578c * 4,0x1fa,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  uVar4 = 0;
  if (DAT_0063578c != 0) {
    do {
      uVar4 = uVar4 + 1;
      *(undefined4 *)(DAT_0052621c + -4 + uVar4 * 4) = 1;
    } while (uVar4 < DAT_0063578c);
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
  puVar2 = &DAT_00525cf8;
  for (iVar3 = 300; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0xffffffff;
    puVar2 = puVar2 + 1;
  }
  puVar2 = &DAT_00525c90;
  for (iVar3 = 0x16; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  _DAT_00525058 = 0;
  _DAT_0052505c = 0;
  _DAT_00525864 = 0;
  _DAT_00525060 = 0;
  _DAT_00525868 = 0;
  return;
}

