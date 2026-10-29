// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0041c4e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041c4e0(undefined4 *param_1)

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
  undefined4 *local_f4;
  undefined4 *puStack_f0;
  float local_dc;
  float local_d8;
  undefined4 local_d0 [13];
  uint local_9c;
  undefined4 local_98;
  undefined1 local_68 [12];
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  if (param_1[0x93] == -1) {
    puStack_f0 = (undefined4 *)0x0;
    local_d0[0] = 0;
    puStack_f8 = local_d0;
    local_f4 = (undefined4 *)0x0;
    local_d0[1] = 0;
    puStack_fc = (undefined4 *)0x1a;
    local_d0[2] = 0;
    local_9c = 0;
    local_98 = 0;
    puStack_100 = (undefined1 *)0x41c524;
    uVar1 = thunk_FUN_004764e0();
    param_1[0x93] = uVar1;
  }
  local_f4 = (undefined4 *)param_1[0x93];
  puStack_f0 = local_d0;
  puStack_f8 = (undefined4 *)0x41c53e;
  iVar2 = thunk_FUN_00477220();
  if (iVar2 != 0) {
    local_d0[0] = param_1[2];
    local_d0[1] = param_1[3];
    local_d0[2] = param_1[4];
    puStack_f0 = (undefined4 *)0x41c56d;
    local_9c = __ftol();
    if ((undefined1 *)param_1[0xac] != (undefined1 *)0xffffffff) {
      local_dc = (float)local_9c / (float)(int)DAT_004cf1b8;
      if (local_dc < _DAT_004c7084) {
        local_dc = 0.0;
      }
      if ((float)_DAT_004c7070 < local_dc) {
        local_dc = 1.0;
      }
      if ((float)_DAT_004c7470 <= local_dc) {
        local_d8 = 1.0;
      }
      else {
        local_d8 = local_dc * (float)_DAT_004c7460;
      }
      puStack_f0 = (undefined4 *)0x0;
      local_f4 = (undefined4 *)0x45000000;
      puStack_f8 = (undefined4 *)0x44800000;
      uStack_104 = 0x41c5fe;
      puStack_100 = (undefined1 *)param_1[0xac];
      puStack_fc = param_1 + 2;
      thunk_FUN_0049ea50();
      puStack_f8 = (undefined4 *)param_1[0xac];
      local_f4 = (undefined4 *)((local_dc * (float)_DAT_004c7450 + (float)_DAT_004c7440) * local_d8)
      ;
      puStack_f0 = (undefined4 *)0x0;
      puStack_fc = (undefined4 *)0x41c626;
      thunk_FUN_0049f750();
      puStack_f8 = (undefined4 *)param_1[0xac];
      local_f4 = (undefined4 *)(local_dc * (float)_DAT_004c7470 + (float)_DAT_004c7070);
      puStack_f0 = (undefined4 *)0x0;
      puStack_fc = (undefined4 *)0x41c64a;
      thunk_FUN_0049f7f0();
    }
    if ((DAT_004cf1b8 < local_9c) && (DAT_005238a0 == 0)) {
      local_9c = DAT_004cf1b8;
      _DAT_004cf1a4 = (float)DAT_004cf1b8;
      DAT_005238a0 = 1;
      puStack_f0 = (undefined4 *)param_1[0x27];
      local_f4 = (undefined4 *)*param_1;
      param_1[0xc] = puStack_f0;
      param_1[0x8a] = 6;
      param_1[0xd] = 0;
      puStack_f8 = (undefined4 *)0x41c6ad;
      uVar1 = thunk_FUN_0043c500();
      param_1[0xe] = uVar1;
      if (param_1[0x95] == -1) {
        puStack_f0 = (undefined4 *)0x1;
        local_f4 = param_1;
        puStack_f8 = (undefined4 *)0x41c6c8;
        thunk_FUN_00408660();
        puStack_f8 = (undefined4 *)0x0;
        puStack_fc = (undefined4 *)0x0;
        local_20 = 1;
        local_5c = param_1[0x5e];
        local_24 = 0xff00ff;
        local_58 = param_1[0x5f];
        local_50 = DAT_00578d24;
        puStack_100 = local_68;
        local_54 = param_1[0x60];
        uStack_104 = 10;
        local_4c = DAT_00578d28;
        local_48 = DAT_00578d2c;
        local_34 = 0x20;
        local_30 = 0;
        local_2c = 1;
        local_28 = 400;
        uStack_108 = 0x41c758;
        uVar1 = thunk_FUN_004764e0();
        param_1[0x95] = uVar1;
        param_1[0x96] = 0xffffffff;
      }
    }
    if ((((int)local_9c <= (int)(DAT_004cf1b8 - 0x708)) && (DAT_005238a0 != 0)) &&
       (param_1[0x95] != -1)) {
      uVar3 = local_9c;
      if (0 < DAT_004daad0) {
        puStack_f0 = (undefined4 *)0x0;
        local_f4 = (undefined4 *)0x1;
        puStack_fc = (undefined4 *)0x41c79d;
        puStack_f8 = (undefined4 *)param_1[0x95];
        uVar3 = thunk_FUN_00479300();
      }
      param_1[0x95] = 0xffffffff;
      DAT_00566998 = 0x104;
      local_f4 = (undefined4 *)param_1[0x46];
      puStack_f0 = (undefined4 *)0x0;
      puStack_f8 = (undefined4 *)CONCAT22((short)(uVar3 >> 0x10),*(short *)(param_1 + 6) << 3);
      puStack_fc = (undefined4 *)0x41c7c6;
      thunk_FUN_00463690();
    }
    if ((((int)local_9c < 0xa1) && (DAT_005238a0 != 0)) && (local_9c != 0)) {
      _DAT_004cf1a4 = 160.0;
      DAT_005238a0 = 0;
      puStack_f0 = (undefined4 *)param_1[0x21];
      local_f4 = (undefined4 *)*param_1;
      local_9c = 0xa0;
      param_1[0xc] = puStack_f0;
      param_1[0x8a] = 0;
      param_1[0xd] = 0;
      puStack_f8 = (undefined4 *)0x41c813;
      uVar1 = thunk_FUN_0043c500();
      param_1[0xe] = uVar1;
    }
    uVar1 = param_1[0x93];
    puStack_f0 = (undefined4 *)0x0;
    puVar4 = local_d0;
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


