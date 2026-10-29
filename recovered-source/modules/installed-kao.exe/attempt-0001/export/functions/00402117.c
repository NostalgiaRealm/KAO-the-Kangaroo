/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402117 thunk_FUN_004a3970
 * Signature and identifiers may be inferred. Body: 00402117-0040211b
 * Decompiler message: 
 */

void thunk_FUN_004a3970(undefined4 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uStack_40c;
  undefined4 uStack_408;
  undefined4 uStack_404;
  undefined1 auStack_400 [1024];
  
  thunk_FUN_004a4b30(auStack_400,0x400);
  piVar1 = (int *)(&DAT_0061a410 + param_2 * 4);
  FUN_004b361a(auStack_400,s_Num____d_004cdd80,piVar1);
  if (0x40 < *piVar1) {
    thunk_FUN_0042ec60(s_Too_many_keys_in_enemy___004df7b4);
  }
  iVar4 = 0;
  if (0 < *piVar1) {
    puVar3 = (undefined4 *)(&DAT_005f6414 + param_2 * 0x24);
    do {
      thunk_FUN_004a4b30(auStack_400,0x400);
      iVar2 = FUN_004b361a(auStack_400,s__f____f____f_004df7a4,&uStack_404,&uStack_40c,&uStack_408);
      if (iVar2 != 3) {
        thunk_FUN_0042ec60(s_Error_in_parsing_ENEMIES_DEF_at_l_004df774,iVar4);
      }
      puVar3[-1] = uStack_404;
      *puVar3 = uStack_40c;
      iVar2 = *piVar1;
      puVar3[1] = uStack_408;
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 0x240;
    } while (iVar4 < iVar2);
  }
  thunk_FUN_004a3260(&DAT_005f6410,*piVar1,param_2);
  return;
}

