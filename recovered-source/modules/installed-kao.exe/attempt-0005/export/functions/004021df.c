/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004021df thunk_FUN_00474230
 * Signature and identifiers may be inferred. Body: 004021df-004021e3
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00474230(int *param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c53b6;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  *param_1 = (int)param_2;
  if ((int)param_2 < param_1[1]) {
    param_1[1] = (int)param_2;
  }
  iVar2 = param_1[2];
  iVar3 = 0;
  if (iVar2 == 0) {
    piVar1 = (int *)thunk_FUN_0049a380((int)param_2 * 0xc + 4,0x62,
                                       s_c__tate_tatuator_denis_ainc_safe_004cd338);
    uStack_4 = 1;
    if (piVar1 == (int *)0x0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = piVar1 + 1;
      *piVar1 = (int)param_2;
      FUN_004b3a96(piVar4,0xc,param_2,thunk_FUN_00474460,thunk_FUN_0040e360);
    }
    param_1[2] = (int)piVar4;
  }
  else if (param_2 == (int *)0x0) {
    if (iVar2 != 0) {
      FUN_004b3526(iVar2,0xc,*(undefined4 *)(iVar2 + -4),thunk_FUN_0040e360);
      thunk_FUN_0049a740(iVar2 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
    }
    param_1[2] = 0;
  }
  else {
    piVar1 = (int *)thunk_FUN_0049a380((int)param_2 * 0xc + 4,0x62,
                                       s_c__tate_tatuator_denis_ainc_safe_004cd338);
    uStack_4 = 0;
    if (piVar1 == (int *)0x0) {
      param_2 = (int *)0x0;
    }
    else {
      *piVar1 = (int)param_2;
      FUN_004b3a96(piVar1 + 1,0xc,param_2,thunk_FUN_00474460,thunk_FUN_0040e360);
      param_2 = piVar1 + 1;
    }
    uStack_4 = 0xffffffff;
    if (0 < param_1[1]) {
      piVar1 = param_2 + 1;
      do {
        piVar4 = (int *)(param_1[2] + (-4 - (int)param_2) + (int)piVar1);
        piVar1[1] = piVar4[2];
        if (*piVar4 == 0) {
          iVar2 = 0;
        }
        else {
          iVar2 = thunk_FUN_0049a270(*piVar4,0x35,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        }
        piVar1[-1] = iVar2;
        if (piVar4[1] == 0) {
          iVar2 = 0;
        }
        else {
          iVar2 = thunk_FUN_0049a270(piVar4[1],0x36,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        }
        *piVar1 = iVar2;
        iVar3 = iVar3 + 1;
        piVar1 = piVar1 + 3;
      } while (iVar3 < param_1[1]);
    }
    iVar2 = param_1[2];
    if (iVar2 != 0) {
      FUN_004b3526(iVar2,0xc,*(undefined4 *)(iVar2 + -4),thunk_FUN_0040e360);
      thunk_FUN_0049a740(iVar2 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
    }
    param_1[2] = (int)param_2;
  }
  ExceptionList = pvStack_c;
  return;
}

