/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403134 thunk_FUN_00474780
 * Signature and identifiers may be inferred. Body: 00403134-00403138
 * Decompiler message: 
 */

undefined4 * __thiscall thunk_FUN_00474780(undefined4 *param_1,int *param_2)

{
  undefined4 uVar1;
  
  param_1[2] = param_2[2];
  if (*param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = thunk_FUN_0049a270(*param_2,0x35,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  }
  *param_1 = uVar1;
  if (param_2[1] != 0) {
    uVar1 = thunk_FUN_0049a270(param_2[1],0x36,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
    param_1[1] = uVar1;
    return param_1;
  }
  param_1[1] = 0;
  return param_1;
}

