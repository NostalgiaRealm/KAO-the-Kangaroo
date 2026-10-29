// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402bfd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041c4e0(undefined4 *param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 auStack_158 [20];
  undefined4 uStack_108;
  undefined4 uStack_104;
  undefined1 *puStack_100;
  undefined4 *puStack_fc;
  undefined4 *puStack_f8;
  undefined4 *puStack_f4;
  undefined4 *puStack_f0;
  float fStack_dc;
  float fStack_d8;
  undefined4 auStack_d0 [13];
  uint uStack_9c;
  undefined4 uStack_98;
  undefined1 auStack_68 [12];
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  
  if (param_1[0x93] == -1) {
    puStack_f0 = (undefined4 *)0x0;
    auStack_d0[0] = 0;
    puStack_f8 = auStack_d0;
    puStack_f4 = (undefined4 *)0x0;
    auStack_d0[1] = 0;
    puStack_fc = (undefined4 *)0x1a;
    auStack_d0[2] = 0;
    uStack_9c = 0;
    uStack_98 = 0;
    puStack_100 = (undefined1 *)0x41c524;
    uVar1 = thunk_FUN_004764e0();
    param_1[0x93] = uVar1;
  }
  puStack_f4 = (undefined4 *)param_1[0x93];
  puStack_f0 = auStack_d0;
  puStack_f8 = (undefined4 *)0x41c53e;
  iVar2 = thunk_FUN_00477220();
  if (iVar2 != 0) {
    auStack_d0[0] = param_1[2];
    auStack_d0[1] = param_1[3];
    auStack_d0[2] = param_1[4];
    puStack_f0 = (undefined4 *)0x41c56d;
    uStack_9c = __ftol();
    if ((undefined1 *)param_1[0xac] != (undefined1 *)0xffffffff) {
      fStack_dc = (float)uStack_9c / (float)(int)DAT_004cf1b8;
      if (fStack_dc < _DAT_004c7084) {
        fStack_dc = 0.0;
      }
      if ((float)_DAT_004c7070 < fStack_dc) {
        fStack_dc = 1.0;
      }
      if ((float)_DAT_004c7470 <= fStack_dc) {
        fStack_d8 = 1.0;
      }
      else {
        fStack_d8 = fStack_dc * (float)_DAT_004c7460;
      }
      puStack_f0 = (undefined4 *)0x0;
      puStack_f4 = (undefined4 *)0x45000000;
      puStack_f8 = (undefined4 *)0x44800000;
      uStack_104 = 0x41c5fe;
      puStack_100 = (undefined1 *)param_1[0xac];
      puStack_fc = param_1 + 2;
      thunk_FUN_0049ea50();
      puStack_f8 = (undefined4 *)param_1[0xac];
      puStack_f4 = (undefined4 *)
                   ((fStack_dc * (float)_DAT_004c7450 + (float)_DAT_004c7440) * fStack_d8);
      puStack_f0 = (undefined4 *)0x0;
      puStack_fc = (undefined4 *)0x41c626;
      thunk_FUN_0049f750();
      puStack_f8 = (undefined4 *)param_1[0xac];
      puStack_f4 = (undefined4 *)(fStack_dc * (float)_DAT_004c7470 + (float)_DAT_004c7070);
      puStack_f0 = (undefined4 *)0x0;
      puStack_fc = (undefined4 *)0x41c64a;
      thunk_FUN_0049f7f0();
    }
    if ((DAT_004cf1b8 < uStack_9c) && (DAT_005238a0 == 0)) {
      uStack_9c = DAT_004cf1b8;
      _DAT_004cf1a4 = (float)DAT_004cf1b8;
      DAT_005238a0 = 1;
      puStack_f0 = (undefined4 *)param_1[0x27];
      puStack_f4 = (undefined4 *)*param_1;
      param_1[0xc] = puStack_f0;
      param_1[0x8a] = 6;
      param_1[0xd] = 0;
      puStack_f8 = (undefined4 *)0x41c6ad;
      uVar1 = thunk_FUN_0043c500();
      param_1[0xe] = uVar1;
      if (param_1[0x95] == -1) {
        puStack_f0 = (undefined4 *)0x1;
        puStack_f4 = param_1;
        puStack_f8 = (undefined4 *)0x41c6c8;
        thunk_FUN_00408660();
        puStack_f8 = (undefined4 *)0x0;
        puStack_fc = (undefined4 *)0x0;
        uStack_20 = 1;
        uStack_5c = param_1[0x5e];
        uStack_24 = 0xff00ff;
        uStack_58 = param_1[0x5f];
        uStack_50 = DAT_00578d24;
        puStack_100 = auStack_68;
        uStack_54 = param_1[0x60];
        uStack_104 = 10;
        uStack_4c = DAT_00578d28;
        uStack_48 = DAT_00578d2c;
        uStack_34 = 0x20;
        uStack_30 = 0;
        uStack_2c = 1;
        uStack_28 = 400;
        uStack_108 = 0x41c758;
        uVar1 = thunk_FUN_004764e0();
        param_1[0x95] = uVar1;
        param_1[0x96] = 0xffffffff;
      }
    }
    if ((((int)uStack_9c <= (int)(DAT_004cf1b8 - 0x708)) && (DAT_005238a0 != 0)) &&
       (param_1[0x95] != -1)) {
      uVar3 = uStack_9c;
      if (0 < DAT_004daad0) {
        puStack_f0 = (undefined4 *)0x0;
        puStack_f4 = (undefined4 *)0x1;
        puStack_fc = (undefined4 *)0x41c79d;
        puStack_f8 = (undefined4 *)param_1[0x95];
        uVar3 = thunk_FUN_00479300();
      }
      param_1[0x95] = 0xffffffff;
      DAT_00566998 = 0x104;
      puStack_f4 = (undefined4 *)param_1[0x46];
      puStack_f0 = (undefined4 *)0x0;
      puStack_f8 = (undefined4 *)CONCAT22((short)(uVar3 >> 0x10),*(short *)(param_1 + 6) << 3);
      puStack_fc = (undefined4 *)0x41c7c6;
      thunk_FUN_00463690();
    }
    if ((((int)uStack_9c < 0xa1) && (DAT_005238a0 != 0)) && (uStack_9c != 0)) {
      _DAT_004cf1a4 = 160.0;
      DAT_005238a0 = 0;
      puStack_f0 = (undefined4 *)param_1[0x21];
      puStack_f4 = (undefined4 *)*param_1;
      uStack_9c = 0xa0;
      param_1[0xc] = puStack_f0;
      param_1[0x8a] = 0;
      param_1[0xd] = 0;
      puStack_f8 = (undefined4 *)0x41c813;
      uVar1 = thunk_FUN_0043c500();
      param_1[0xe] = uVar1;
    }
    uVar1 = param_1[0x93];
    puStack_f0 = (undefined4 *)0x0;
    puVar4 = auStack_d0;
    puVar5 = auStack_158;
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    thunk_FUN_00477190(uVar1);
  }
  return;
}


