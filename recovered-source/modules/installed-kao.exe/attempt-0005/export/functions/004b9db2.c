/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b9db2 FUN_004b9db2
 * Signature and identifiers may be inferred. Body: 004b9db2-004b9ec1;004b9ed5-004b9f75;004b9f88-004b9fd5
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Unable to track spacebase fully for stack */

int FUN_004b9db2(int param_1,uint param_2,undefined4 param_3,int param_4,undefined4 param_5,
                int param_6,int param_7,int param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  int aiStack_70 [5];
  undefined1 auStack_5c [4];
  int iStack_58;
  int iStack_54;
  uint uStack_50;
  undefined *puStack_4c;
  int iStack_48;
  undefined4 uStack_44;
  int iStack_40;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004c9cc8;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if (DAT_00647c90 == 0) {
    iStack_40 = 0;
    uStack_44 = 0;
    iStack_48 = 1;
    puStack_4c = &DAT_004c9cc4;
    uStack_50 = 0x100;
    iStack_54 = 0;
    iStack_58 = 0x4b9dfa;
    ExceptionList = &local_14;
    iVar3 = CallDLL();
    if (iVar3 == 0) {
      iStack_40 = 0;
      uStack_44 = 0;
      iStack_48 = 1;
      puStack_4c = &DAT_005e7d08;
      uStack_50 = 0x100;
      iStack_54 = 0;
      iStack_58 = 0x4b9e16;
      iVar3 = CallDLL();
      if (iVar3 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      DAT_00647c90 = 2;
    }
    else {
      DAT_00647c90 = 1;
    }
  }
  if (0 < param_4) {
    iStack_40 = param_4;
    uStack_44 = param_3;
    iStack_48 = 0x4b9e38;
    param_4 = FUN_004b9fd6();
  }
  if (DAT_00647c90 == 2) {
    iStack_40 = param_6;
    uStack_44 = param_5;
    iStack_48 = param_4;
    puStack_4c = (undefined *)param_3;
    uStack_50 = param_2;
    iStack_54 = param_1;
    iStack_58 = 0x4b9e5f;
    iVar3 = CallDLL();
    ExceptionList = local_14;
    return iVar3;
  }
  if (DAT_00647c90 == 1) {
    if (param_7 == 0) {
      param_7 = DAT_00647cac;
    }
    iStack_40 = 0;
    uStack_44 = 0;
    iStack_48 = param_4;
    puStack_4c = (undefined *)param_3;
    uStack_50 = (-(uint)(param_8 != 0) & 8) + 1;
    iStack_54 = param_7;
    iStack_58 = 0x4b9e97;
    iVar3 = CallDLL();
    if (iVar3 != 0) {
      puVar4 = (undefined1 *)(iVar3 * 2 + 3U & 0xfffffffc);
      iStack_58 = 0x4b9eb4;
      iVar1 = -(int)puVar4;
      local_8 = 0xffffffff;
      if (&iStack_54 != (int *)puVar4) {
        *(int *)((int)&iStack_58 + iVar1) = iVar3;
        *(int *)(auStack_5c + iVar1) = (int)&iStack_54 + iVar1;
        *(int *)((int)aiStack_70 + iVar1 + 0x10) = param_4;
        *(undefined4 *)((int)aiStack_70 + iVar1 + 0xc) = param_3;
        *(undefined4 *)((int)aiStack_70 + iVar1 + 8) = 1;
        *(int *)((int)aiStack_70 + iVar1 + 4) = param_7;
        puVar6 = (undefined1 *)((int)aiStack_70 + iVar1);
        *(undefined4 *)((int)aiStack_70 + iVar1) = 0x4b9eef;
        iVar5 = CallDLL();
        if (iVar5 != 0) {
          *(undefined4 *)(puVar6 + -4) = 0;
          *(undefined4 *)(puVar6 + -8) = 0;
          *(int *)(puVar6 + -0xc) = iVar3;
          *(int *)((int)puVar6 + -0x10) = (int)&iStack_54 + iVar1;
          *(uint *)(puVar6 + -0x14) = param_2;
          *(int *)(puVar6 + -0x18) = param_1;
          puVar7 = puVar6 + -0x1c;
          *(undefined4 *)(puVar6 + -0x1c) = 0x4b9f05;
          iVar5 = CallDLL();
          if (iVar5 != 0) {
            if ((param_2 & 0x400) == 0) {
              puVar4 = (undefined1 *)(iVar5 * 2 + 3U & 0xfffffffc);
              *(undefined4 *)(puVar7 + -4) = 0x4b9f68;
              iVar2 = -(int)puVar4;
              local_8 = 0xffffffff;
              if (puVar7 == puVar4) {
                ExceptionList = local_14;
                return 0;
              }
              *(int *)(puVar7 + iVar2 + -4) = iVar5;
              *(int *)(puVar7 + iVar2 + -8) = (int)puVar7 + iVar2;
              *(int *)(puVar7 + iVar2 + -0xc) = iVar3;
              *(int *)(puVar7 + iVar2 + -0x10) = (int)&iStack_54 + iVar1;
              *(uint *)(puVar7 + iVar2 + -0x14) = param_2;
              *(int *)(puVar7 + iVar2 + -0x18) = param_1;
              puVar8 = puVar7 + iVar2 + -0x1c;
              *(undefined4 *)(puVar7 + iVar2 + -0x1c) = 0x4b9fa0;
              iVar3 = CallDLL();
              if (iVar3 == 0) {
                ExceptionList = local_14;
                return 0;
              }
              *(undefined4 *)(puVar8 + -4) = 0;
              *(undefined4 *)(puVar8 + -8) = 0;
              if (param_6 == 0) {
                *(undefined4 *)(puVar8 + -0xc) = 0;
                *(undefined4 *)(puVar8 + -0x10) = 0;
              }
              else {
                *(int *)(puVar8 + -0xc) = param_6;
                *(undefined4 *)(puVar8 + -0x10) = param_5;
              }
              *(int *)(puVar8 + -0x14) = iVar5;
              *(int *)(puVar8 + -0x18) = (int)puVar7 + iVar2;
              *(undefined4 *)(puVar8 + -0x1c) = 0x220;
              *(int *)(puVar8 + -0x20) = param_7;
              *(undefined4 *)(puVar8 + -0x24) = 0x4b9fc5;
              iVar5 = CallDLL();
              iVar3 = iVar5;
            }
            else {
              if (param_6 == 0) {
                ExceptionList = local_14;
                return iVar5;
              }
              if (param_6 < iVar5) {
                ExceptionList = local_14;
                return 0;
              }
              *(int *)(puVar7 + -4) = param_6;
              *(undefined4 *)(puVar7 + -8) = param_5;
              *(int *)(puVar7 + -0xc) = iVar3;
              *(int *)(puVar7 + -0x10) = (int)&iStack_54 + iVar1;
              *(uint *)(puVar7 + -0x14) = param_2;
              *(int *)(puVar7 + -0x18) = param_1;
              *(undefined4 *)(puVar7 + -0x1c) = 0x4b9f38;
              iVar3 = CallDLL();
            }
            if (iVar3 != 0) {
              ExceptionList = local_14;
              return iVar5;
            }
          }
        }
      }
    }
  }
  ExceptionList = local_14;
  return 0;
}

