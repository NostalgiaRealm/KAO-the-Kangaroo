// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004689f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004689f0(void)

{
  int iVar1;
  float *pfVar2;
  float local_94;
  float local_90;
  float local_8c;
  float local_88;
  float local_84 [4];
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  int local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_3c;
  undefined1 local_1c [28];
  
  if (DAT_004daad0 != 0) {
    iVar1 = thunk_FUN_004a09f0(&local_88,&DAT_00578d24);
    if (iVar1 == 0) {
      DAT_00578d94 = 0;
    }
    else {
      if (DAT_00578d94 == 0) {
        local_90 = local_88 + _DAT_004c7684;
        pfVar2 = local_84;
        for (iVar1 = 0x1a; iVar1 != 0; iVar1 = iVar1 + -1) {
          *pfVar2 = 0.0;
          pfVar2 = pfVar2 + 1;
        }
        local_8c = DAT_00578d2c;
        local_84[2] = DAT_00578d2c;
        local_64 = DAT_00578d2c;
        local_84[1] = DAT_00578d28;
        local_94 = DAT_00578d24;
        local_84[0] = DAT_00578d24;
        local_6c = DAT_00578d24;
        local_68 = local_90;
        thunk_FUN_004764e0(0x19,local_84,0,1);
      }
      DAT_00578d94 = 1;
    }
    if (DAT_00565fb8 == 0) {
      DAT_00578d90 = 0;
      if (DAT_00578df8 != 0) {
        thunk_FUN_0049e950(DAT_004dab00,1);
        DAT_004dab00 = 0xffffffff;
        thunk_FUN_0049e620(DAT_00566b78,0,0,0,0,1);
      }
    }
    else {
      if (DAT_00578d90 == 0) {
        local_84[1] = DAT_00578d28;
        local_94 = DAT_00578d24;
        local_84[0] = DAT_00578d24;
        local_6c = DAT_00578d24;
        local_8c = DAT_00578d2c;
        local_90 = DAT_00566a7c;
        local_84[2] = DAT_00578d2c;
        local_68 = DAT_00566a7c;
        local_64 = DAT_00578d2c;
        thunk_FUN_004764e0(0x19,local_84,0,1);
        DAT_004dab00 = thunk_FUN_0049e620(DAT_005669ac,0,0,0,&DAT_00578df8,1);
      }
      DAT_00578d90 = 1;
    }
    if (DAT_00557d3c % 0x14 == 0) {
      local_94 = DAT_00578d24;
      local_8c = DAT_00578d2c;
      local_90 = DAT_00566a7c;
      if (DAT_00565fb8 != 0) {
        iVar1 = thunk_FUN_00444d60(&local_94,local_1c,0,0x42480000);
        if ((iVar1 != 0) && (DAT_00578d28 < local_90)) {
          local_84[0] = local_94;
          local_84[1] = local_90;
          local_84[2] = local_8c;
          local_50 = 0x20;
          local_4c = 0x82;
          local_48 = 0x1e;
          thunk_FUN_004764e0(6,local_84,0,1);
          if (DAT_00557d3c % 200 != 0) {
            local_84[3] = DAT_00578d24 - _DAT_004c71dc;
            local_74 = DAT_00578d28;
            local_70 = DAT_00578d2c - _DAT_004c71dc;
            local_68 = local_90;
            local_3c = 0;
            local_6c = local_94 + _DAT_004c71dc;
            local_64 = local_8c + _DAT_004c71dc;
            local_50 = thunk_FUN_00499240(2);
            local_50 = local_50 + 2;
            local_4c = 1;
            local_44 = 1;
            thunk_FUN_004764e0(5,local_84,0,1);
          }
        }
      }
    }
    if (DAT_00557d3c == 0) {
      local_84[0] = DAT_00578d24;
      local_84[1] = DAT_00578d28;
      local_84[2] = DAT_00578d2c;
      thunk_FUN_004764e0(0x1b,local_84,0,1);
    }
  }
  return;
}


