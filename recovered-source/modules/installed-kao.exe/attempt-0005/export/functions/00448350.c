/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00448350 FUN_00448350
 * Signature and identifiers may be inferred. Body: 00448350-00448449
 * Decompiler message: 
 */

void FUN_00448350(undefined4 *param_1,uint *param_2,uint param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined1 local_424 [24];
  undefined1 local_40c [1024];
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c51db;
  local_c = ExceptionList;
  puVar4 = param_1;
  ExceptionList = &local_c;
  for (uVar3 = param_3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  *param_2 = 0;
  thunk_FUN_004a4870(param_4,0,1);
  local_4 = 0;
  cVar1 = thunk_FUN_004a4b30(local_40c,0x400);
  while (cVar1 != '\0') {
    if (param_3 <= *param_2) {
      thunk_FUN_004a4a50(local_424,s_Too_many_names_in_queue__max__i_004d2da0,param_3);
    }
    FUN_004c105d(local_40c);
    uVar2 = thunk_FUN_0049a270(local_40c,0x97,s_C__Tate_Tatuator_denis_asrc_game_004d2d74);
    param_1[*param_2] = uVar2;
    *param_2 = *param_2 + 1;
    cVar1 = thunk_FUN_004a4b30(local_40c,0x400);
  }
  local_4 = 0xffffffff;
  thunk_FUN_004a4a00();
  ExceptionList = local_c;
  return;
}

