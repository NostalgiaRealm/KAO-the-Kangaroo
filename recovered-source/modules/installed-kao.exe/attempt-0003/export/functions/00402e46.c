/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e46 thunk_FUN_004737d0
 * Signature and identifiers may be inferred. Body: 00402e46-00402e4a
 * Decompiler message: 
 */

void __thiscall
thunk_FUN_004737d0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5,
                  int param_6)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  char cVar4;
  undefined4 uVar5;
  char *pcVar6;
  byte *_Str1;
  char *pcVar7;
  int iVar8;
  byte *pbVar9;
  uint uVar10;
  int iVar11;
  byte *_Str2;
  undefined4 *puVar12;
  bool bVar13;
  int iStack_434;
  undefined1 auStack_424 [22];
  char acStack_40e [1026];
  void *pvStack_c;
  code *pcStack_8;
  uint uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c5356;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  uVar5 = thunk_FUN_0049a270(param_2,0x11c,s_C__Tate_Tatuator_denis_asrc_pars_004dc7a4);
  *(undefined4 *)(param_1 + 0xc) = uVar5;
  *(undefined4 *)(param_1 + 0x10) = param_4;
  *(undefined4 *)(param_1 + 0x14) = param_3;
  *(undefined4 *)(param_1 + 0x18) = 0;
  thunk_FUN_00473ec0(0);
  if (param_5 != 0) {
    thunk_FUN_004a4870(param_2,0,param_6 != 0);
    uStack_4 = 0;
LAB_00473865:
    cVar4 = thunk_FUN_004a4b30(acStack_40e + 2,0x400);
    if (cVar4 != '\0') {
      uVar10 = 0xffffffff;
      pcVar6 = acStack_40e + 2;
      do {
        if (uVar10 == 0) break;
        uVar10 = uVar10 - 1;
        cVar4 = *pcVar6;
        pcVar6 = pcVar6 + 1;
      } while (cVar4 != '\0');
      if ((acStack_40e[2] == '[') && (acStack_40e[~uVar10] == ']')) {
        acStack_40e[~uVar10] = '\0';
        uVar5 = thunk_FUN_0042ef00(acStack_40e + 3);
        thunk_FUN_00473ec0(uVar5);
      }
      else {
        pcVar6 = _strchr(acStack_40e + 2,0x3d);
        if (pcVar6 == (char *)0x0) {
          thunk_FUN_004a4a50(auStack_424,s_parse_error__004db018);
        }
        *pcVar6 = '\0';
        _Str1 = (byte *)thunk_FUN_0042ef00(acStack_40e + 2);
        pcVar7 = (char *)thunk_FUN_0042ef00(pcVar6 + 1);
        uVar10 = 0xffffffff;
        pcVar6 = pcVar7;
        do {
          if (uVar10 == 0) break;
          uVar10 = uVar10 - 1;
          cVar4 = *pcVar6;
          pcVar6 = pcVar6 + 1;
        } while (cVar4 != '\0');
        if ((*pcVar7 == '\"') && (pcVar7[~uVar10 - 2] == '\"')) {
          pcVar7[~uVar10 - 2] = '\0';
          pcVar7 = (char *)thunk_FUN_0042ef00(pcVar7 + 1);
        }
        iVar8 = *(int *)(param_1 + 0x18);
        iStack_434 = 0;
        if (0 < *(int *)(iVar8 + 4)) {
          iVar11 = 0;
          do {
            puVar12 = (undefined4 *)(*(int *)(iVar8 + 8) + iVar11);
            _Str2 = (byte *)*puVar12;
            pbVar9 = _Str1;
            if (*(int *)(param_1 + 0x10) == 0) {
              do {
                bVar1 = *pbVar9;
                bVar13 = bVar1 < *_Str2;
                if (bVar1 != *_Str2) {
LAB_00473989:
                  iVar8 = (1 - (uint)bVar13) - (uint)(bVar13 != 0);
                  goto LAB_0047398e;
                }
                if (bVar1 == 0) break;
                bVar1 = pbVar9[1];
                bVar13 = bVar1 < _Str2[1];
                if (bVar1 != _Str2[1]) goto LAB_00473989;
                _Str2 = _Str2 + 2;
                pbVar9 = pbVar9 + 2;
              } while (bVar1 != 0);
              iVar8 = 0;
            }
            else {
              iVar8 = __strcmpi((char *)_Str1,(char *)_Str2);
            }
LAB_0047398e:
            if (iVar8 == 0) {
              puVar12[2] = 1;
              if (puVar12 != (undefined4 *)0x0) {
                thunk_FUN_004a4a50(auStack_424,s_key___s__already_defined__004dc784,_Str1);
                goto LAB_00473865;
              }
              break;
            }
            iStack_434 = iStack_434 + 1;
            iVar11 = iVar11 + 0xc;
            iVar8 = *(int *)(param_1 + 0x18);
          } while (iStack_434 < *(int *)(iVar8 + 4));
        }
        iVar8 = thunk_FUN_0049a270(_Str1,0x20,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        iVar11 = thunk_FUN_0049a270(pcVar7,0x21,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        uStack_4 = CONCAT31(uStack_4._1_3_,1);
        piVar2 = *(int **)(param_1 + 0x18);
        if (*piVar2 < piVar2[1] + 1) {
          thunk_FUN_00474230(*piVar2 + 1);
        }
        iVar3 = piVar2[1];
        piVar2[1] = iVar3 + 1;
        puVar12 = (undefined4 *)(piVar2[2] + iVar3 * 0xc);
        puVar12[2] = 0;
        if (iVar8 == 0) {
          uVar5 = 0;
        }
        else {
          uVar5 = thunk_FUN_0049a270(iVar8,0x35,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        }
        *puVar12 = uVar5;
        if (iVar11 == 0) {
          uVar5 = 0;
        }
        else {
          uVar5 = thunk_FUN_0049a270(iVar11,0x36,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        }
        puVar12[1] = uVar5;
        uStack_4 = uStack_4 & 0xffffff00;
        if (iVar8 != 0) {
          thunk_FUN_0049a740(iVar8,0x29,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        }
        if (iVar11 != 0) {
          thunk_FUN_0049a740(iVar11,0x2d,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
        }
      }
      goto LAB_00473865;
    }
    thunk_FUN_00473ec0(0);
    uStack_4 = 0xffffffff;
    thunk_FUN_004a4a00();
  }
  ExceptionList = pvStack_c;
  return;
}

