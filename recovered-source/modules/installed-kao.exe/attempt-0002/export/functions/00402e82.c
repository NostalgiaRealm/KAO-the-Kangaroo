/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e82 thunk_FUN_0049e060
 * Signature and identifiers may be inferred. Body: 00402e82-00402e86
 * Decompiler message: 
 */

void thunk_FUN_0049e060(int param_1,float param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  if ((DAT_005e3564 == 0) && (*(float *)(&DAT_005ccfac + param_1 * 0x24) != param_2)) {
    *(float *)(&DAT_005ccfac + param_1 * 0x24) = param_2;
    piVar1 = (int *)(&DAT_005ccf98)[param_1 * 9];
    iVar3 = *piVar1;
    uVar2 = __ftol();
    iVar3 = (**(code **)(iVar3 + 0x40))(piVar1,uVar2);
    if (iVar3 != 0) {
      thunk_FUN_0042ec60(s_Cant_Set_pan___004df2a0);
    }
  }
  return;
}

