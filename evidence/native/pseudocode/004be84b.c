// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004be84b

undefined4
FUN_004be84b(UINT param_1,undefined4 param_2,byte *param_3,int param_4,byte *param_5,int param_6,
            UINT param_7)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  byte *pbVar4;
  int iVar5;
  UINT UStack_68;
  undefined4 uStack_64;
  byte *pbStack_60;
  int iStack_5c;
  byte *pbStack_58;
  uint *puStack_54;
  uint local_40;
  byte local_3a [14];
  undefined1 *local_2c;
  undefined1 *local_28;
  int local_24;
  int local_20;
  undefined1 *local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004ca0c8;
  puStack_10 = &LAB_004b6fec;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffb0;
  ExceptionList = &local_14;
  puVar1 = &stack0xffffffb0;
  if (DAT_00647e0c == 0) {
    puStack_54 = (uint *)0x1;
    pbStack_58 = &DAT_004c9cc4;
    iStack_5c = 1;
    pbStack_60 = &DAT_004c9cc4;
    uStack_64 = 0;
    UStack_68 = 0;
    ExceptionList = &local_14;
    iVar2 = CallDLL();
    if (iVar2 == 0) {
      puStack_54 = (uint *)0x1;
      pbStack_58 = &DAT_005e7d08;
      iStack_5c = 1;
      pbStack_60 = &DAT_005e7d08;
      uStack_64 = 0;
      UStack_68 = 0;
      iVar2 = CallDLL();
      if (iVar2 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      DAT_00647e0c = 2;
      puVar1 = local_1c;
    }
    else {
      DAT_00647e0c = 1;
      puVar1 = local_1c;
    }
  }
  local_1c = puVar1;
  if (0 < param_4) {
    puStack_54 = (uint *)param_4;
    pbStack_58 = param_3;
    iStack_5c = 0x4be8ce;
    param_4 = FUN_004beac8();
  }
  if (0 < param_6) {
    puStack_54 = (uint *)param_6;
    pbStack_58 = param_5;
    iStack_5c = 0x4be8e5;
    param_6 = FUN_004beac8();
  }
  if (DAT_00647e0c == 2) {
    puStack_54 = (uint *)param_6;
    pbStack_58 = param_5;
    pbStack_60 = param_3;
    uStack_64 = param_2;
    UStack_68 = param_1;
    iStack_5c = param_4;
    uVar3 = CallDLL();
    ExceptionList = local_14;
    return uVar3;
  }
  if (DAT_00647e0c == 1) {
    if (param_7 == 0) {
      param_7 = DAT_00647cac;
    }
    if ((param_4 == 0) || (param_6 == 0)) {
      if (param_4 == param_6) {
        ExceptionList = local_14;
        return 2;
      }
      if (1 < param_6) {
        ExceptionList = local_14;
        return 1;
      }
      if (1 < param_4) {
        ExceptionList = local_14;
        return 3;
      }
      puStack_54 = &local_40;
      pbStack_58 = (byte *)param_7;
      iStack_5c = 0x4be95b;
      iVar2 = CallDLL();
      if (iVar2 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      if (0 < param_4) {
        if (local_40 < 2) {
          ExceptionList = local_14;
          return 3;
        }
        pbVar4 = local_3a;
        while( true ) {
          if (local_3a[0] == 0) {
            ExceptionList = local_14;
            return 3;
          }
          if (pbVar4[1] == 0) break;
          if ((*pbVar4 <= *param_3) && (*param_3 <= pbVar4[1])) {
            ExceptionList = local_14;
            return 2;
          }
          pbVar4 = pbVar4 + 2;
          local_3a[0] = *pbVar4;
        }
        ExceptionList = local_14;
        return 3;
      }
      if (0 < param_6) {
        if (local_40 < 2) {
          ExceptionList = local_14;
          return 1;
        }
        pbVar4 = local_3a;
        while( true ) {
          if (local_3a[0] == 0) {
            ExceptionList = local_14;
            return 1;
          }
          if (pbVar4[1] == 0) break;
          if ((*pbVar4 <= *param_5) && (*param_5 <= pbVar4[1])) {
            ExceptionList = local_14;
            return 2;
          }
          pbVar4 = pbVar4 + 2;
          local_3a[0] = *pbVar4;
        }
        ExceptionList = local_14;
        return 1;
      }
    }
    puStack_54 = (uint *)0x0;
    pbStack_58 = (byte *)0x0;
    pbStack_60 = param_3;
    uStack_64 = 9;
    UStack_68 = param_7;
    iStack_5c = param_4;
    local_20 = CallDLL();
    if (local_20 != 0) {
      local_8 = 0;
      FUN_004b3b20();
      local_8 = 0xffffffff;
      if ((&stack0x00000000 != (undefined1 *)0x68) &&
         (local_28 = (undefined1 *)&UStack_68, local_1c = (undefined1 *)&UStack_68,
         iVar2 = MultiByteToWideChar(param_7,1,(LPCSTR)param_3,param_4,(LPWSTR)&UStack_68,local_20),
         iVar2 != 0)) {
        iVar2 = MultiByteToWideChar(param_7,9,(LPCSTR)param_5,param_6,(LPWSTR)0x0,0);
        if (iVar2 != 0) {
          local_8 = 1;
          local_24 = iVar2;
          FUN_004b3b20();
          local_8 = 0xffffffff;
          if ((&stack0x00000000 != (undefined1 *)0x68) &&
             (local_2c = (undefined1 *)&UStack_68, local_1c = (undefined1 *)&UStack_68,
             iVar5 = CallDLL(param_7,1,param_5,param_6,&UStack_68,iVar2), iVar5 != 0)) {
            uVar3 = CallDLL(param_1,param_2,local_28,local_20,&UStack_68,iVar2);
            ExceptionList = local_14;
            return uVar3;
          }
        }
      }
    }
  }
  ExceptionList = local_14;
  return 0;
}


