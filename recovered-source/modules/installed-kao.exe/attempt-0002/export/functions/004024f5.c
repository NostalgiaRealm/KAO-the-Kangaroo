/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024f5 thunk_FUN_00437c00
 * Signature and identifiers may be inferred. Body: 004024f5-004024f9
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_00437c00(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  
  if ((DAT_00557d3c & 3) == 0) {
    _DAT_00525c80 = 0.0;
    _DAT_00525cf0 = 0;
    _DAT_00525048 = 0.0;
    _DAT_00525c84 = 0.0;
    DAT_00525cf4 = 0;
    _DAT_0052504c = 0.0;
    _DAT_00525c74 = 0.0;
    _DAT_00525c88 = 0.0;
    _DAT_00525050 = 0.0;
    _DAT_005261a8 = 0;
    _DAT_00525c78 = 0.0;
    _DAT_00525ce8 = 0;
    DAT_005261ac = 0;
    _DAT_00525c7c = 0.0;
    DAT_00525cec = 0;
  }
  thunk_FUN_00432cd0();
  thunk_FUN_0046d380(&DAT_00566028);
  thunk_FUN_004315c0();
  thunk_FUN_00431c90();
  uVar6 = *(undefined4 *)(DAT_005261f4 + DAT_005261ec + 4);
  uVar4 = *(uint *)(DAT_005261f4 + DAT_005261ec + 8);
  if (*(int *)(DAT_005261f4 + DAT_005261ec) != DAT_004d06e8) {
    thunk_FUN_0042ec60(s_dw2__Frame__i__i___bad_frame_chu_004d0940,DAT_00526200,DAT_005261f4);
  }
  DAT_00526200 = DAT_00526200 + 1;
  DAT_005261f4 = DAT_005261f4 + 0xc;
  if (0x100000 < uVar4) {
    thunk_FUN_0042ec60(s_dw2__Buffer_too_small___i_kb_to_l_004d0910,uVar4 + 0x3ff >> 10);
  }
  thunk_FUN_00437a60(DAT_005261ec,uVar6);
  DAT_0056602c = DAT_0056602c + _DAT_00525c80;
  DAT_00566038._0_2_ = (short)DAT_00566038 + DAT_00525cf0;
  DAT_00566038._2_2_ = DAT_00566038._2_2_ + DAT_00525cf2;
  DAT_0056603c._0_2_ = (short)DAT_0056603c + DAT_00525cf4;
  DAT_00566030 = DAT_00566030 + _DAT_00525c84;
  DAT_00566078._0_2_ = (short)DAT_00566078 + DAT_00525ce8;
  DAT_00566078._2_2_ = DAT_00566078._2_2_ + DAT_00525cea;
  DAT_0056607c._0_2_ = (short)DAT_0056607c + DAT_00525cec;
  DAT_00566034 = DAT_00566034 + _DAT_00525c88;
  DAT_0057d774._0_2_ = (short)DAT_0057d774 + DAT_005261a8;
  DAT_0057d774._2_2_ = DAT_0057d774._2_2_ + DAT_005261aa;
  DAT_0057d778 = DAT_0057d778 + DAT_005261ac;
  DAT_0056606c = DAT_0056606c + _DAT_00525c74;
  DAT_00566070 = DAT_00566070 + _DAT_00525c78;
  DAT_00566074 = DAT_00566074 + _DAT_00525c7c;
  DAT_0057d768 = _DAT_00525048 + DAT_0057d768;
  DAT_0057d76c = _DAT_0052504c + DAT_0057d76c;
  DAT_0057d770 = _DAT_00525050 + DAT_0057d770;
  thunk_FUN_004352a0();
  thunk_FUN_00436d20();
  uVar4 = 0;
  if (DAT_006357a0 != 0) {
    puVar3 = (undefined4 *)(DAT_0063579c + 0x6c);
    puVar2 = (undefined4 *)(DAT_00526214 + 8);
    do {
      puVar3[2] = puVar2[1];
      *puVar3 = *puVar2;
      puVar3[-2] = puVar2[-1];
      puVar3[-0xe] = puVar2[-2];
      puVar3 = puVar3 + 0x28;
      uVar4 = uVar4 + 1;
      puVar2 = puVar2 + 4;
    } while (uVar4 < DAT_006357a0);
  }
  thunk_FUN_004ab130(DAT_00557d3c & 3);
  iVar5 = 0;
  if (0 < DAT_005a95a8) {
    do {
      iVar1 = *(int *)(DAT_00526218 + iVar5 * 4);
      if (iVar1 == 0) {
        uVar6 = 1;
LAB_00437ec9:
        thunk_FUN_00491640(iVar5,uVar6);
      }
      else if (iVar1 == 1) {
        thunk_FUN_004916c0(iVar5);
      }
      else if (iVar1 == 2) {
        uVar6 = 0;
        goto LAB_00437ec9;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < DAT_005a95a8);
  }
  DAT_00578d1c = DAT_00566038;
  DAT_00578d20 = (short)DAT_0056603c;
  return DAT_005261c4 - DAT_00557d3c;
}

