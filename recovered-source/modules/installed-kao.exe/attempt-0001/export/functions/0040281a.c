/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040281a thunk_FUN_0040f580
 * Signature and identifiers may be inferred. Body: 0040281a-0040281e
 * Decompiler message: 
 */

int * __thiscall thunk_FUN_0040f580(int *param_1,byte param_2)

{
  if ((param_2 & 2) != 0) {
    FUN_004b3526(param_1,0xc,param_1[-1],thunk_FUN_0040e360);
    if ((param_2 & 1) != 0) {
      thunk_FUN_0049a740(param_1 + -1,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
    }
    return param_1 + -1;
  }
  param_1[2] = 0;
  if (*param_1 != 0) {
    thunk_FUN_0049a740(*param_1,0x29,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
    *param_1 = 0;
  }
  if (param_1[1] != 0) {
    thunk_FUN_0049a740(param_1[1],0x2d,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
    param_1[1] = 0;
  }
  if ((param_2 & 1) != 0) {
    thunk_FUN_0049a740(param_1,0x5e,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  return param_1;
}

