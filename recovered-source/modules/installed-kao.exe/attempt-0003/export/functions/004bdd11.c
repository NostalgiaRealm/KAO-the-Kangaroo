/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bdd11 FUN_004bdd11
 * Signature and identifiers may be inferred. Body: 004bdd11-004bde09;004bde15-004bde59
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Unable to track spacebase fully for stack */

undefined4
FUN_004bdd11(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5
            ,int param_6,int param_7)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  int aiStack_6c [4];
  undefined4 uStack_5c;
  int aiStack_58 [2];
  int iStack_50;
  int iStack_4c;
  undefined4 uStack_48;
  undefined *puStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 local_20 [4];
  undefined1 *local_1c;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004ca0b8;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  local_14 = ExceptionList;
  local_1c = &stack0xffffffc8;
  iVar3 = DAT_00647e00;
  ExceptionList = &local_14;
  puVar4 = &stack0xffffffc8;
  if (DAT_00647e00 == 0) {
    puStack_3c = local_20;
    uStack_40 = 1;
    puStack_44 = &DAT_004c9cc4;
    uStack_48 = 1;
    iStack_4c = 0x4bdd56;
    ExceptionList = &local_14;
    iVar1 = CallDLL();
    iVar3 = 1;
    puVar4 = local_1c;
    if (iVar1 == 0) {
      puStack_3c = local_20;
      uStack_40 = 1;
      puStack_44 = &DAT_005e7d08;
      uStack_48 = 1;
      iStack_4c = 0;
      iStack_50 = 0x4bdd70;
      iVar3 = CallDLL();
      if (iVar3 == 0) {
        ExceptionList = local_14;
        return 0;
      }
      iVar3 = 2;
      puVar4 = local_1c;
    }
  }
  local_1c = puVar4;
  DAT_00647e00 = iVar3;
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
      aiStack_58[1] = 0x4bdddc;
      iVar3 = CallDLL();
      if (iVar3 != 0) {
        local_8 = 0;
        puVar4 = (undefined1 *)(iVar3 * 2 + 3U & 0xfffffffc);
        aiStack_58[1] = 0x4bddf5;
        iVar1 = -(int)puVar4;
        local_1c = (undefined1 *)((int)&iStack_50 + iVar1);
        *(int *)((int)aiStack_58 + iVar1 + 4) = iVar3 * 2;
        *(undefined4 *)((int)aiStack_58 + iVar1) = 0;
        *(int *)((int)&uStack_5c + iVar1) = (int)&iStack_50 + iVar1;
        *(undefined4 *)((int)aiStack_6c + iVar1 + 0xc) = 0x4bde05;
        _memset(*(void **)((int)&uStack_5c + iVar1),*(int *)((int)aiStack_58 + iVar1),
                *(size_t *)((int)aiStack_58 + iVar1 + 4));
        local_8 = 0xffffffff;
        if (&iStack_50 != (int *)puVar4) {
          *(int *)((int)aiStack_58 + iVar1 + 4) = iVar3;
          *(int *)((int)aiStack_58 + iVar1) = (int)&iStack_50 + iVar1;
          *(undefined4 *)((int)&uStack_5c + iVar1) = param_3;
          *(undefined4 *)((int)aiStack_6c + iVar1 + 0xc) = param_2;
          *(undefined4 *)((int)aiStack_6c + iVar1 + 8) = 1;
          *(int *)((int)aiStack_6c + iVar1 + 4) = param_5;
          puVar5 = (undefined1 *)((int)aiStack_6c + iVar1);
          *(undefined4 *)((int)aiStack_6c + iVar1) = 0x4bde32;
          iVar3 = CallDLL();
          if (iVar3 != 0) {
            *(undefined4 *)(puVar5 + -4) = param_4;
            *(int *)(puVar5 + -8) = iVar3;
            *(int *)((int)puVar5 + -0xc) = (int)&iStack_50 + iVar1;
            *(undefined4 *)(puVar5 + -0x10) = param_1;
            *(undefined4 *)(puVar5 + -0x14) = 0x4bde44;
            uVar2 = CallDLL();
            ExceptionList = local_14;
            return uVar2;
          }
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
  uVar2 = CallDLL();
  ExceptionList = local_14;
  return uVar2;
}

