/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10001dad FUN_10001dad
 * Signature and identifiers may be inferred. Body: 10001dad-10001ee1;10001ee3-10001eeb
 * Decompiler message: 
 */

/* WARNING: Instruction at (ram,0x10001ee5) overlaps instruction at (ram,0x10001ee4)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

char * FUN_10001dad(int param_1)

{
  int iVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  char *pcVar10;
  char acStack_88 [100];
  char acStack_24 [16];
  undefined4 uStack_14;
  uint uStack_10;
  undefined4 uStack_c;
  uint uStack_8;
  
  FUN_1000a641(8,0);
  if (DAT_100155dc == '\0') {
    DAT_100155dc = '\x01';
    _DAT_10017a58 = *(int *)(param_1 + -4) - _DAT_100120dc;
    _DAT_10017a38 = reviewed_CallDLL + (-DAT_10012100 - _DAT_10012110);
    DAT_100155d8 = 0;
    if ((((_DAT_10017a14 == _DAT_10017a58) && (_DAT_10017a24 == _DAT_10017a38)) &&
        (_DAT_100120d4 == _DAT_10017a58)) &&
       ((_DAT_100120f4 == _DAT_10017a38 && (_DAT_100120e0 != 0)))) {
      uVar7 = FUN_100018f1();
      DAT_100155d8 = (byte)uVar7;
      if ((uVar7 & 0xff) + _DAT_100155f0 != 0) {
        DAT_100155e4 = SetTimer((HWND)0x0,0,1000,_DAT_100155e8);
        _DAT_10017b70 = FUN_10001c24();
      }
    }
    _DAT_100155ec = 0;
    _DAT_100155f4 = 0;
  }
  uVar7 = _DAT_10017b70;
  iVar1 = param_1 - _DAT_10017a58;
  if (_DAT_100155f0 + _DAT_100155ec == 0) {
    FUN_10001828();
    iVar8 = FUN_10003c19();
    _DAT_100155f4 = _DAT_100155f4 + iVar8;
  }
  if (_DAT_100155f0 + _DAT_100155ec == 1) {
    iVar8 = FUN_100062bf();
    _DAT_100155f4 = _DAT_100155f4 + iVar8;
    if (DAT_100155f8 == 1) {
      FUN_100017be();
    }
  }
  if (_DAT_100155f0 + _DAT_100155ec == 2) {
    iVar8 = FUN_100091b9();
    _DAT_100155f4 = _DAT_100155f4 + iVar8;
  }
  if ((2 < _DAT_100155f0 + _DAT_100155ec) && (_DAT_100155f0 + _DAT_100155ec < 0x32)) {
    iVar8 = FUN_100094c8();
    _DAT_100155f4 = _DAT_100155f4 + iVar8;
    uVar9 = FUN_100093b6();
    _DAT_100155f4 = _DAT_100155f4 + uVar9 * -3;
  }
  if (_DAT_100155f0 + _DAT_100155ec == 0x32) {
    uRam10017a40 = FUN_1000a37a(0x13);
    uRam10017b80 = FUN_1000a37a(8);
    uRam10017a5c = FUN_1000a37a(4);
    uRam10017a44 = FUN_1000a37a(2);
    uRam10017b7c = FUN_1000a4b6(8,1);
    pcVar10 = (char *)(uint)DAT_100155d8;
    if (pcVar10 != (char *)0x0) {
      DAT_100155d8 = 0;
      return pcVar10;
    }
    FUN_100035d7();
  }
  if ((_DAT_100155f0 + _DAT_100155ec < 3) && (_DAT_100155f4 != 0)) {
    DAT_100155e0 = 1;
    FUN_10001d47();
  }
  uStack_14 = (uint)uStack_14._2_2_ << 0x10;
  while ((*(int *)((uStack_14 & 0xffff) * 9 + 0x10012118) != iVar1 &&
         ((uStack_14 & 0xffff) < uRam10012114))) {
    uStack_14 = CONCAT22(uStack_14._2_2_,(short)uStack_14 + 1);
  }
  if (uRam10012114 <= (uStack_14 & 0xffff)) {
    _sprintf(acStack_88,s_Address_not_found_in_table__Prog_10015630);
    _sprintf(acStack_24,s_Error_10015660);
    return acStack_88;
  }
  DAT_10017a18 = *(char *)((uStack_14 & 0xffff) * 9 + 0x10012120);
  uStack_8 = uVar7 ^ _DAT_100155f4 ^ *(uint *)((uStack_14 & 0xffff) * 9 + 0x1001211c);
  uStack_10 = CONCAT22(uStack_10._2_2_,1);
  uStack_c = (uint)uStack_c._2_2_ << 0x10;
  do {
    if (uRam10012114 <= (uStack_c & 0xffff)) {
code_r0x100023ec:
      pcVar10 = (char *)((uStack_8 ^ uRam10017a40 ^ (uint)uRam10017b80 ^ (uint)uRam10017a5c ^
                          (uint)uRam10017a44 ^ (uint)uRam10017b7c) + _DAT_10017a58);
      if (0x32 < _DAT_100155f0 + _DAT_100155ec) {
        iVar1 = iVar1 + _DAT_10017a58;
        if (DAT_10017a18 == '\x01') {
          *(undefined1 *)(iVar1 + -5) = 0x25;
        }
        *(char **)(iVar1 + -4) = pcVar10;
      }
      if (_DAT_100155f0 + _DAT_100155ec < 300) {
        _DAT_100155ec = _DAT_100155ec + 1;
      }
      if (_DAT_100155f0 + _DAT_100155ec < 0x32) {
        FUN_1000a641(8,1);
      }
      return pcVar10;
    }
    while( true ) {
      if (*(int *)(&DAT_10016589 + (uStack_10 & 0xffff) * 0x24) +
          *(int *)(&DAT_10016585 + (uStack_10 & 0xffff) * 0x24) != 0) break;
      uVar2 = (short)uStack_10 + 1;
      uStack_10 = CONCAT22(uStack_10._2_2_,uVar2);
      if (0x13 < uVar2) {
        uStack_10 = CONCAT22(uStack_10._2_2_,1);
      }
    }
    if ((uStack_c & 0xffff) == (uStack_14 & 0xffff)) {
      FUN_1000a641(uStack_10 & 0xffff,0);
      uVar2 = FUN_1000a37a(uStack_10 & 0xffff);
      uStack_8 = uStack_8 ^ uVar2;
      if (_DAT_100155f0 + _DAT_100155ec < 0x32) {
        uVar2 = FUN_1000a37a(0x13);
        uVar3 = FUN_1000a37a(8);
        uVar4 = FUN_1000a37a(4);
        uVar5 = FUN_1000a37a(2);
        uVar6 = FUN_1000a4b6(8,1);
        uStack_8 = uStack_8 ^ uVar2 ^ (uint)uVar3 ^ (uint)uVar4 ^ (uint)uVar5 ^ (uint)uVar6;
      }
      goto code_r0x100023ec;
    }
    uVar2 = (short)uStack_10 + 1;
    uStack_10 = CONCAT22(uStack_10._2_2_,uVar2);
    if (0x13 < uVar2) {
      uStack_10 = CONCAT22(uStack_10._2_2_,1);
    }
    uStack_c = CONCAT22(uStack_c._2_2_,(short)uStack_c + 1);
  } while( true );
}

