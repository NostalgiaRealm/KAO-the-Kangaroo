/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004936d0 FUN_004936d0
 * Signature and identifiers may be inferred. Body: 004936d0-004937ed
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004936d0(undefined4 param_1)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  undefined1 local_824 [24];
  undefined1 local_80c [1024];
  undefined1 local_40c [1024];
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c543b;
  local_c = ExceptionList;
  DAT_005b4510 = 0;
  ExceptionList = &local_c;
  FUN_004b364e(local_40c,s_world__s_pictgrms_def_004de6ec,param_1);
  thunk_FUN_004a4870(local_40c,0,1);
  local_4 = 0;
  cVar2 = thunk_FUN_004a4b30(local_80c,0x400);
  while (cVar2 != '\0') {
    if (DAT_005b4510 == 4) {
      thunk_FUN_004a4a50(local_824,s_Too_many_pictograms__004de6d0);
    }
    iVar1 = DAT_005b4510;
    DAT_005b4510 = DAT_005b4510 + 1;
    uVar3 = thunk_FUN_00453440(local_80c,s_pictgrms__004de6c4,1,0,0);
    (&DAT_005b451c)[iVar1 * 2] = uVar3;
    cVar2 = thunk_FUN_004a4b30(local_80c,0x400);
  }
  local_4 = 0xffffffff;
  DAT_005b4538 = 0xffffffff;
  DAT_005b453c = 0xffffffff;
  _DAT_005b4540 = 0xffffffff;
  _DAT_005b4544 = 0xffffffff;
  thunk_FUN_004a4a00();
  ExceptionList = local_c;
  return;
}

