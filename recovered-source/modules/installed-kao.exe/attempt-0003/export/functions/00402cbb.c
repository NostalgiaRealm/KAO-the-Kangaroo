/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402cbb thunk_FUN_0040f450
 * Signature and identifiers may be inferred. Body: 00402cbb-00402cbf
 * Decompiler message: 
 */

int * __thiscall thunk_FUN_0040f450(int *param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c514b;
  pvStack_c = ExceptionList;
  piVar2 = (int *)0x0;
  ExceptionList = &pvStack_c;
  *param_1 = param_2;
  param_1[1] = 0;
  if (0 < param_2) {
    piVar1 = (int *)thunk_FUN_0049a380(param_2 * 0x10 + 4,0x62,
                                       s_c__tate_tatuator_denis_ainc_safe_004cd338);
    uStack_4 = 0;
    if (piVar1 != (int *)0x0) {
      piVar2 = piVar1 + 1;
      *piVar1 = param_2;
      FUN_004b3a96(piVar2,0x10,param_2,thunk_FUN_0040f520,thunk_FUN_0040e270);
    }
  }
  param_1[2] = (int)piVar2;
  ExceptionList = pvStack_c;
  return param_1;
}

