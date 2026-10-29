// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004bdd11

undefined4
FUN_004bdd11(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5
            ,int param_6,int param_7)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iStack_50;
  int iStack_4c;
  undefined4 uStack_48;
  undefined *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 local_20 [4];
  undefined1 *local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004ca0b8;
  puStack_10 = &LAB_004b6fec;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffc8;
  iVar4 = DAT_00647e00;
  ExceptionList = &local_14;
  puVar1 = &stack0xffffffc8;
  if (DAT_00647e00 == 0) {
    puStack_3c = local_20;
    uStack_40 = 1;
    puStack_44 = &DAT_004c9cc4;
    uStack_48 = 1;
    iStack_4c = 0x4bdd56;
    ExceptionList = &local_14;
    iVar2 = CallDLL();
    iVar4 = 1;
    puVar1 = local_1c;
    if (iVar2 == 0) {
      puStack_3c = local_20;
      uStack_40 = 1;
      puStack_44 = &DAT_005e7d08;
      uStack_48 = 1;
      iStack_4c = 0;
      iStack_50 = 0x4bdd70;
      iVar4 = CallDLL();
      if (iVar4 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      iVar4 = 2;
      puVar1 = local_1c;
    }
  }
  local_1c = puVar1;
  DAT_00647e00 = iVar4;
  if (DAT_00647e00 != 2) {
    if (DAT_00647e00 == 1) {
      if (param_5 == 0) {
        param_5 = DAT_00647cac;
      }
      puStack_3c = (undefined1 *)0x0;
      uStack_40 = 0;
      puStack_44 = (undefined *)param_3;
      uStack_48 = param_2;
      iStack_4c = (-(uint)(param_7 != 0) & 8) + 1;
      iStack_50 = param_5;
      iVar4 = CallDLL();
      if (iVar4 != 0) {
        local_8 = 0;
        FUN_004b3b20();
        local_1c = (undefined1 *)&iStack_50;
        _memset(&iStack_50,0,iVar4 * 2);
        local_8 = 0xffffffff;
        if ((&stack0x00000000 != (undefined1 *)0x50) &&
           (iVar4 = CallDLL(param_5,1,param_2,param_3,&iStack_50,iVar4), iVar4 != 0)) {
          uVar3 = CallDLL(param_1,&iStack_50,iVar4,param_4);
          ExceptionList = local_14;
          return uVar3;
        }
      }
    }
    ExceptionList = local_14;
    return 0;
  }
  if (param_6 == 0) {
    param_6 = DAT_00647c9c;
  }
  puStack_3c = (undefined1 *)param_4;
  uStack_40 = param_3;
  puStack_44 = (undefined *)param_2;
  uStack_48 = param_1;
  iStack_50 = 0x4bdda4;
  iStack_4c = param_6;
  uVar3 = CallDLL();
  ExceptionList = local_14;
  return uVar3;
}


