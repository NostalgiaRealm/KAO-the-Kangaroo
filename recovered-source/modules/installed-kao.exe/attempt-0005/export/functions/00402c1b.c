/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c1b thunk_FUN_0040e460
 * Signature and identifiers may be inferred. Body: 00402c1b-00402c1f
 * Decompiler message: 
 */

void thunk_FUN_0040e460(undefined4 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_4a4 [24];
  undefined1 auStack_48c [128];
  undefined1 auStack_40c [1024];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c512b;
  pvStack_c = ExceptionList;
  puVar1 = &DAT_00513db4;
  ExceptionList = &pvStack_c;
  do {
    *puVar1 = 0xffffffff;
    puVar1 = puVar1 + 0xb8;
  } while ((int)puVar1 < 0x51f5b4);
  DAT_004cd5b8 = 0x8c016377;
  FUN_004b364e(auStack_48c,s_world__s_enemies_def_004cdd8c,param_1);
  iVar3 = 0;
  thunk_FUN_004a4870(auStack_48c,0,1);
  uStack_4 = 0;
  thunk_FUN_004a4b30(auStack_40c,0x400);
  iVar2 = FUN_004b361a(auStack_40c,s_Num____d_004cdd80,&DAT_00513c30);
  if (iVar2 != 1) {
    thunk_FUN_0042ec60(s_Cant_parse_Num___enemies__from_f_004cdd44);
  }
  if (0x40 < DAT_00513c30) {
    thunk_FUN_0042ec60(s_Too_many_enemies_to_alloacte_004cdd1c);
  }
  if (0 < DAT_00513c30) {
    do {
      iVar2 = thunk_FUN_0040d160(auStack_4a4,auStack_48c,param_1,iVar3);
      if (iVar2 == 0) {
        iVar3 = iVar3 + -1;
        DAT_00513c30 = DAT_00513c30 + -1;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < DAT_00513c30);
  }
  DAT_004cf1c0 = 0xffffffff;
  DAT_004cf1b4 = 0xffffffff;
  DAT_004cd5bc = 0xffffffff;
  uStack_4 = 0xffffffff;
  thunk_FUN_004a4a00();
  ExceptionList = pvStack_c;
  return;
}

