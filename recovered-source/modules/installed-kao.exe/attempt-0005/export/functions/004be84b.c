/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004be84b FUN_004be84b
 * Signature and identifiers may be inferred. Body: 004be84b-004bea01;004bea18-004bea70;004bea83-004beac7
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Unable to track spacebase fully for stack */

undefined4
FUN_004be84b(int param_1,undefined4 param_2,byte *param_3,int param_4,byte *param_5,int param_6,
            int param_7)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  byte *pbVar4;
  undefined1 *puVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  UINT aUStack_84 [2];
  DWORD aDStack_7c [5];
  int iStack_68;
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
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004ca0c8;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffb0;
  ExceptionList = &local_14;
  puVar5 = &stack0xffffffb0;
  if (DAT_00647e0c == 0) {
    puStack_54 = (uint *)0x1;
    pbStack_58 = &DAT_004c9cc4;
    iStack_5c = 1;
    pbStack_60 = &DAT_004c9cc4;
    uStack_64 = 0;
    iStack_68 = 0;
    aDStack_7c[4] = 0x4be88f;
    ExceptionList = &local_14;
    iVar2 = CallDLL();
    if (iVar2 == 0) {
      puStack_54 = (uint *)0x1;
      pbStack_58 = &DAT_005e7d08;
      iStack_5c = 1;
      pbStack_60 = &DAT_005e7d08;
      uStack_64 = 0;
      iStack_68 = 0;
      aDStack_7c[4] = 0x4be8ac;
      iVar2 = CallDLL();
      if (iVar2 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      DAT_00647e0c = 2;
      puVar5 = local_1c;
    }
    else {
      DAT_00647e0c = 1;
      puVar5 = local_1c;
    }
  }
  local_1c = puVar5;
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
    iStack_68 = param_1;
    aDStack_7c[4] = 0x4be90a;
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
    iStack_68 = param_7;
    aDStack_7c[4] = 0x4be9da;
    iStack_5c = param_4;
    local_20 = CallDLL();
    if (local_20 != 0) {
      puVar5 = (undefined1 *)(local_20 * 2 + 3U & 0xfffffffc);
      aDStack_7c[4] = 0x4be9f4;
      iVar2 = -(int)puVar5;
      local_1c = (undefined1 *)((int)&iStack_68 + iVar2);
      local_28 = (undefined1 *)((int)&iStack_68 + iVar2);
      local_8 = 0xffffffff;
      if (&iStack_68 != (int *)puVar5) {
        *(int *)((int)aDStack_7c + iVar2 + 0x10) = local_20;
        *(undefined1 **)((int)aDStack_7c + iVar2 + 0xc) = local_28;
        *(int *)((int)aDStack_7c + iVar2 + 8) = param_4;
        *(byte **)((int)aDStack_7c + iVar2 + 4) = param_3;
        *(undefined4 *)((int)aDStack_7c + iVar2) = 1;
        *(int *)((int)aUStack_84 + iVar2 + 4) = param_7;
        puVar7 = (undefined1 *)((int)aUStack_84 + iVar2);
        *(undefined4 *)((int)aUStack_84 + iVar2) = 0x4bea37;
        iVar2 = MultiByteToWideChar(*(UINT *)((int)aUStack_84 + iVar2 + 4),
                                    *(DWORD *)((int)aDStack_7c + iVar2),
                                    *(LPCSTR *)((int)aDStack_7c + iVar2 + 4),
                                    *(int *)((int)aDStack_7c + iVar2 + 8),
                                    *(LPWSTR *)((int)aDStack_7c + iVar2 + 0xc),
                                    *(int *)((int)aDStack_7c + iVar2 + 0x10));
        if (iVar2 != 0) {
          *(undefined4 *)(puVar7 + -4) = 0;
          *(undefined4 *)(puVar7 + -8) = 0;
          *(int *)(puVar7 + -0xc) = param_6;
          *(byte **)(puVar7 + -0x10) = param_5;
          *(undefined4 *)(puVar7 + -0x14) = 9;
          *(int *)(puVar7 + -0x18) = param_7;
          puVar8 = puVar7 + -0x1c;
          *(undefined4 *)(puVar7 + -0x1c) = 0x4bea4a;
          iVar2 = MultiByteToWideChar(*(UINT *)(puVar7 + -0x18),*(DWORD *)(puVar7 + -0x14),
                                      *(LPCSTR *)(puVar7 + -0x10),*(int *)(puVar7 + -0xc),
                                      *(LPWSTR *)(puVar7 + -8),*(int *)(puVar7 + -4));
          if (iVar2 != 0) {
            puVar5 = (undefined1 *)(iVar2 * 2 + 3U & 0xfffffffc);
            local_24 = iVar2;
            *(undefined4 *)(puVar8 + -4) = 0x4bea63;
            iVar1 = -(int)puVar5;
            local_1c = puVar8 + iVar1;
            local_2c = puVar8 + iVar1;
            local_8 = 0xffffffff;
            if (puVar8 != puVar5) {
              *(int *)(puVar8 + iVar1 + -4) = iVar2;
              *(int *)(puVar8 + iVar1 + -8) = (int)puVar8 + iVar1;
              *(int *)(puVar8 + iVar1 + -0xc) = param_6;
              *(byte **)(puVar8 + iVar1 + -0x10) = param_5;
              *(undefined4 *)(puVar8 + iVar1 + -0x14) = 1;
              *(int *)(puVar8 + iVar1 + -0x18) = param_7;
              puVar9 = puVar8 + iVar1 + -0x1c;
              *(undefined4 *)(puVar8 + iVar1 + -0x1c) = 0x4bea9a;
              iVar6 = CallDLL();
              if (iVar6 != 0) {
                *(int *)(puVar9 + -4) = iVar2;
                *(int *)(puVar9 + -8) = (int)puVar8 + iVar1;
                *(int *)(puVar9 + -0xc) = local_20;
                *(undefined1 **)(puVar9 + -0x10) = local_28;
                *(undefined4 *)(puVar9 + -0x14) = param_2;
                *(int *)(puVar9 + -0x18) = param_1;
                *(undefined4 *)(puVar9 + -0x1c) = 0x4beab2;
                uVar3 = CallDLL();
                ExceptionList = local_14;
                return uVar3;
              }
            }
          }
        }
      }
    }
  }
  ExceptionList = local_14;
  return 0;
}

