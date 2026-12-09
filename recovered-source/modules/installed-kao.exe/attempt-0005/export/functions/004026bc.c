/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004026bc thunk_FUN_004735c0
 * Signature and identifiers may be inferred. Body: 004026bc-004026c0
 * Decompiler message: 
 */

undefined4 __thiscall thunk_FUN_004735c0(int param_1,byte *param_2,undefined4 param_3,int param_4)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  void **ppvVar5;
  int iVar6;
  byte *pbVar7;
  undefined4 uVar8;
  int iVar9;
  byte *_Str2;
  undefined4 *puVar10;
  bool bVar11;
  int iStack_1c;
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c5328;
  pvStack_c = ExceptionList;
  iVar9 = 0;
  iVar6 = *(int *)(param_1 + 0x18);
  iStack_1c = 0;
  ExceptionList = &pvStack_c;
  ppvVar5 = &pvStack_c;
  if (0 < *(int *)(iVar6 + 4)) {
    do {
      ExceptionList = ppvVar5;
      puVar10 = (undefined4 *)(*(int *)(iVar6 + 8) + iVar9);
      _Str2 = (byte *)*puVar10;
      pbVar7 = param_2;
      if (*(int *)(param_1 + 0x10) == 0) {
        do {
          bVar1 = *pbVar7;
          bVar11 = bVar1 < *_Str2;
          if (bVar1 != *_Str2) {
LAB_00473634:
            iVar6 = (1 - (uint)bVar11) - (uint)(bVar11 != 0);
            goto LAB_00473639;
          }
          if (bVar1 == 0) break;
          bVar1 = pbVar7[1];
          bVar11 = bVar1 < _Str2[1];
          if (bVar1 != _Str2[1]) goto LAB_00473634;
          _Str2 = _Str2 + 2;
          pbVar7 = pbVar7 + 2;
        } while (bVar1 != 0);
        iVar6 = 0;
      }
      else {
        iVar6 = __strcmpi((char *)param_2,(char *)_Str2);
      }
LAB_00473639:
      if (iVar6 == 0) {
        puVar10[2] = 1;
        if ((puVar10 != (undefined4 *)0x0) && (param_4 != 0)) {
          ExceptionList = pvStack_c;
          return 0;
        }
        break;
      }
      iVar6 = *(int *)(param_1 + 0x18);
      iStack_1c = iStack_1c + 1;
      iVar9 = iVar9 + 0xc;
      ppvVar5 = ExceptionList;
    } while (iStack_1c < *(int *)(iVar6 + 4));
  }
  iVar6 = thunk_FUN_0049a270(param_2,0x20,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  iVar9 = thunk_FUN_0049a270(param_3,0x21,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  uStack_4 = 0;
  piVar2 = *(int **)(param_1 + 0x18);
  if (*piVar2 < piVar2[1] + 1) {
    thunk_FUN_00474230(*piVar2 + 1);
  }
  iVar3 = piVar2[1];
  iVar4 = piVar2[2];
  piVar2[1] = iVar3 + 1;
  *(undefined4 *)(iVar4 + 8 + iVar3 * 0xc) = 0;
  puVar10 = (undefined4 *)(iVar4 + iVar3 * 0xc);
  if (iVar6 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = thunk_FUN_0049a270(iVar6,0x35,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  }
  *puVar10 = uVar8;
  if (iVar9 == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = thunk_FUN_0049a270(iVar9,0x36,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  }
  puVar10[1] = uVar8;
  uStack_4 = 0xffffffff;
  if (iVar6 != 0) {
    thunk_FUN_0049a740(iVar6,0x29,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  }
  if (iVar9 != 0) {
    thunk_FUN_0049a740(iVar9,0x2d,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  }
  ExceptionList = pvStack_c;
  return 1;
}

