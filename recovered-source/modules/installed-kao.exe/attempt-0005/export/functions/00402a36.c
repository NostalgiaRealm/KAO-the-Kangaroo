/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a36 thunk_FUN_004936d0
 * Signature and identifiers may be inferred. Body: 00402a36-00402a3a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004936d0(undefined4 param_1)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  undefined1 auStack_824 [24];
  undefined1 auStack_80c [1024];
  undefined1 auStack_40c [1024];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c543b;
  pvStack_c = ExceptionList;
  DAT_005b4510 = 0;
  ExceptionList = &pvStack_c;
  FUN_004b364e(auStack_40c,s_world__s_pictgrms_def_004de6ec,param_1);
  thunk_FUN_004a4870(auStack_40c,0,1);
  uStack_4 = 0;
  cVar2 = thunk_FUN_004a4b30(auStack_80c,0x400);
  while (cVar2 != '\0') {
    if (DAT_005b4510 == 4) {
      thunk_FUN_004a4a50(auStack_824,s_Too_many_pictograms__004de6d0);
    }
    iVar1 = DAT_005b4510;
    DAT_005b4510 = DAT_005b4510 + 1;
    uVar3 = thunk_FUN_00453440(auStack_80c,s_pictgrms__004de6c4,1,0,0);
    (&DAT_005b451c)[iVar1 * 2] = uVar3;
    cVar2 = thunk_FUN_004a4b30(auStack_80c,0x400);
  }
  uStack_4 = 0xffffffff;
  DAT_005b4538 = 0xffffffff;
  DAT_005b453c = 0xffffffff;
  _DAT_005b4540 = 0xffffffff;
  _DAT_005b4544 = 0xffffffff;
  thunk_FUN_004a4a00();
  ExceptionList = pvStack_c;
  return;
}

