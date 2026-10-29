/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b55a8 entry
 * Signature and identifiers may be inferred. Body: 004b55a8-004b5692
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void entry(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 local_60 [44];
  uint local_34;
  undefined2 local_30;
  undefined1 *local_1c;
  undefined4 *local_18;
  void *pvStack_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_004c97c8;
  pcStack_10 = seh_registered_dispatcher_004b6fec;
  pvStack_14 = ExceptionList;
  local_1c = &stack0xffffff88;
  ExceptionList = &pvStack_14;
  _DAT_00647bc8 = CallDLL();
  _DAT_00647bd4 = _DAT_00647bc8 >> 8 & 0xff;
  _DAT_00647bd0 = _DAT_00647bc8 & 0xff;
  _DAT_00647bcc = _DAT_00647bd0 * 0x100 + _DAT_00647bd4;
  _DAT_00647bc8 = _DAT_00647bc8 >> 0x10;
  iVar1 = FUN_004ba280(0);
  if (iVar1 == 0) {
    FUN_004b56c3(0x1c);
  }
  local_8 = 0;
  FUN_004b9a9a();
  DAT_006495e0 = CallDLL();
  DAT_00647c30 = FUN_004bd0db();
  FUN_004bce8e();
  FUN_004bcdd5();
  FUN_004b425a();
  local_34 = 0;
  CallDLL(local_60);
  uVar2 = FUN_004bcd7d();
  if ((local_34 & 1) == 0) {
    local_30 = 10;
  }
  uVar5 = 0;
  uVar4 = 0;
  uVar3 = CallDLL(0,0,uVar2,local_30);
  uVar2 = thunk_FUN_004a6f20(uVar3,uVar4,uVar5,uVar2);
  FUN_004b4287(uVar2);
  FUN_004bcbf9(*(undefined4 *)*local_18,local_18);
  return;
}

