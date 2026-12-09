/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017cb thunk_FUN_00474480
 * Signature and identifiers may be inferred. Body: 004017cb-004017cf
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00474480(int *param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int iStack_1c;
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c53f1;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  *param_1 = (int)param_2;
  if ((int)param_2 < param_1[1]) {
    param_1[1] = (int)param_2;
  }
  iVar2 = param_1[2];
  if (iVar2 == 0) {
    piVar1 = (int *)thunk_FUN_0049a380((int)param_2 * 0x10 + 4,0x62,
                                       s_c__tate_tatuator_denis_ainc_safe_004cd338);
    uStack_4 = 4;
    if (piVar1 == (int *)0x0) {
      piVar5 = (int *)0x0;
    }
    else {
      piVar5 = piVar1 + 1;
      *piVar1 = (int)param_2;
      FUN_004b3a96(piVar5,0x10,param_2,thunk_FUN_0040f520,thunk_FUN_0040e270);
    }
  }
  else {
    if (param_2 == (int *)0x0) {
      if (iVar2 != 0) {
        FUN_004b3526(iVar2,0x10,*(undefined4 *)(iVar2 + -4),thunk_FUN_0040e270);
        thunk_FUN_0049a740(iVar2 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
      }
      param_1[2] = 0;
      ExceptionList = pvStack_c;
      return;
    }
    piVar1 = (int *)thunk_FUN_0049a380((int)param_2 * 0x10 + 4,0x62,
                                       s_c__tate_tatuator_denis_ainc_safe_004cd338);
    uStack_4 = 1;
    if (piVar1 == (int *)0x0) {
      param_2 = (int *)0x0;
    }
    else {
      *piVar1 = (int)param_2;
      FUN_004b3a96(piVar1 + 1,0x10,param_2,thunk_FUN_0040f520,thunk_FUN_0040e270);
      param_2 = piVar1 + 1;
    }
    uStack_4 = 0xffffffff;
    iStack_1c = 0;
    if (0 < param_1[1]) {
      piVar1 = param_2 + 2;
      do {
        piVar5 = (int *)((int)piVar1 + param_1[2] + (-8 - (int)param_2));
        if (piVar5[3] == 0) {
          iVar2 = 0;
        }
        else {
          iVar2 = thunk_FUN_0049a270(piVar5[3],0x5e,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        }
        piVar1[1] = iVar2;
        if (*piVar1 != 0) {
          thunk_FUN_0040f580(3);
        }
        iVar2 = *piVar5;
        piVar1[-2] = iVar2;
        piVar1[-1] = piVar5[1];
        if (iVar2 == 0) {
          *piVar1 = 0;
        }
        else {
          piVar3 = (int *)thunk_FUN_0049a380(iVar2 * 0xc + 4,0x62,
                                             s_c__tate_tatuator_denis_ainc_safe_004cd338);
          uStack_4 = 2;
          if (piVar3 == (int *)0x0) {
            piVar4 = (int *)0x0;
          }
          else {
            piVar4 = piVar3 + 1;
            *piVar3 = iVar2;
            FUN_004b3a96(piVar4,0xc,iVar2,thunk_FUN_00474460,thunk_FUN_0040e360);
          }
          *piVar1 = (int)piVar4;
          iVar2 = 0;
          uStack_4 = 0xffffffff;
          if (0 < piVar1[-1]) {
            iVar6 = 0;
            do {
              thunk_FUN_00474780(iVar6 + piVar5[2]);
              iVar2 = iVar2 + 1;
              iVar6 = iVar6 + 0xc;
            } while (iVar2 < piVar1[-1]);
          }
        }
        iStack_1c = iStack_1c + 1;
        piVar1 = piVar1 + 4;
      } while (iStack_1c < param_1[1]);
    }
    iVar2 = param_1[2];
    piVar5 = param_2;
    if (iVar2 != 0) {
      FUN_004b3526(iVar2,0x10,*(undefined4 *)(iVar2 + -4),thunk_FUN_0040e270);
      thunk_FUN_0049a740(iVar2 + -4,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
    }
  }
  param_1[2] = (int)piVar5;
  ExceptionList = pvStack_c;
  return;
}

