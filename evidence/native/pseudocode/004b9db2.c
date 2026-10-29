// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004b9db2

int FUN_004b9db2(int param_1,uint param_2,undefined4 param_3,int param_4,undefined4 param_5,
                int param_6,int param_7,int param_8)

{
  int iVar1;
  int iVar2;
  int iStack_84;
  uint uStack_80;
  undefined1 *puStack_7c;
  int iStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  int iStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  int iStack_60;
  undefined1 *puStack_5c;
  int iStack_58;
  int iStack_54;
  uint uStack_50;
  undefined *puStack_4c;
  int iStack_48;
  undefined4 uStack_44;
  int iStack_40;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004c9cc8;
  puStack_10 = &LAB_004b6fec;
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
    iVar1 = CallDLL();
    if (iVar1 == 0) {
      iStack_40 = 0;
      uStack_44 = 0;
      iStack_48 = 1;
      puStack_4c = &DAT_005e7d08;
      uStack_50 = 0x100;
      iStack_54 = 0;
      iStack_58 = 0x4b9e16;
      iVar1 = CallDLL();
      if (iVar1 == 0) {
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
    iVar1 = CallDLL();
    ExceptionList = local_14;
    return iVar1;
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
    iVar1 = CallDLL();
    if (iVar1 != 0) {
      local_8 = 0;
      iStack_58 = 0x4b9eb4;
      FUN_004b3b20();
      local_8 = 0xffffffff;
      if (&stack0x00000000 != (undefined1 *)0x54) {
        iStack_60 = param_4;
        uStack_64 = param_3;
        uStack_68 = 1;
        iStack_6c = param_7;
        uStack_70 = 0x4b9eef;
        puStack_5c = (undefined1 *)&iStack_54;
        iStack_58 = iVar1;
        iVar2 = CallDLL();
        if (iVar2 != 0) {
          uStack_70 = 0;
          uStack_74 = 0;
          uStack_80 = param_2;
          iStack_84 = param_1;
          puStack_7c = (undefined1 *)&iStack_54;
          iStack_78 = iVar1;
          iVar2 = CallDLL();
          if (iVar2 != 0) {
            if ((param_2 & 0x400) == 0) {
              local_8 = 1;
              FUN_004b3b20();
              local_8 = 0xffffffff;
              if (&stack0x00000000 == (undefined1 *)0x84) {
                ExceptionList = local_14;
                return 0;
              }
              iVar1 = CallDLL(param_1,param_2,&iStack_54,iVar1,&iStack_84,iVar2);
              if (iVar1 == 0) {
                ExceptionList = local_14;
                return 0;
              }
              if (param_6 == 0) {
                param_6 = 0;
                param_5 = 0;
              }
              iVar2 = CallDLL(param_7,0x220,&iStack_84,iVar2,param_5,param_6,0,0);
              iVar1 = iVar2;
            }
            else {
              if (param_6 == 0) {
                ExceptionList = local_14;
                return iVar2;
              }
              if (param_6 < iVar2) {
                ExceptionList = local_14;
                return 0;
              }
              iVar1 = CallDLL(param_1,param_2,&iStack_54,iVar1,param_5,param_6);
            }
            if (iVar1 != 0) {
              ExceptionList = local_14;
              return iVar2;
            }
          }
        }
      }
    }
  }
  ExceptionList = local_14;
  return 0;
}


