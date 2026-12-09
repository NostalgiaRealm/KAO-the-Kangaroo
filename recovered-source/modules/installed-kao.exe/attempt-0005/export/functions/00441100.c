/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00441100 FUN_00441100
 * Signature and identifiers may be inferred. Body: 00441100-00441367
 * Decompiler message: 
 */

undefined4 FUN_00441100(uint *param_1,int *param_2,char *param_3,int param_4)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  char *_Str2;
  undefined **ppuVar7;
  uint uVar8;
  undefined4 *puVar9;
  
  if (*param_3 == '\0') {
    return 2;
  }
  uVar8 = 0;
  ppuVar7 = &PTR_DAT_004d1408;
  do {
    uVar6 = 0xffffffff;
    pcVar3 = *ppuVar7;
    do {
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    iVar2 = FUN_004c0fb0(param_3,*ppuVar7,~uVar6 - 1);
    if (iVar2 == 0) {
      if (uVar8 < 0xc) {
        if ((&PTR_thunk_FUN_004401e0_004d1410)[uVar8 * 3] == (undefined *)0x0) {
          return 2;
        }
        pcVar3 = _strchr(param_3,0x24);
        if (pcVar3 != (char *)0x0) {
          _Str2 = &DAT_004d1be8;
          if (DAT_00559c9c == 0) {
            _Str2 = &DAT_004d1be0;
          }
          iVar2 = __strcmpi(pcVar3,_Str2);
          if (iVar2 != 0) {
            return 1;
          }
        }
        *param_1 = uVar8;
        iVar2 = (*(code *)(&PTR_thunk_FUN_004401e0_004d1410)[uVar8 * 3])(param_3 + (~uVar6 - 1));
        *param_2 = iVar2;
        return 3;
      }
      break;
    }
    ppuVar7 = ppuVar7 + 3;
    uVar8 = uVar8 + 1;
  } while (ppuVar7 < &PTR_DAT_004d1498);
  if (param_4 == 0) {
    return 2;
  }
  iVar2 = __strcmpi(param_3,&DAT_004d24d4);
  if ((iVar2 == 0) || (iVar2 = __strcmpi(param_3,&DAT_004d24d0), iVar2 == 0)) {
    *param_2 = 1;
    *param_1 = 7;
    return 3;
  }
  iVar2 = __strcmpi(param_3,s_FALSE_004d24c8);
  if ((iVar2 == 0) || (iVar2 = __strcmpi(param_3,&DAT_004d24c4), iVar2 == 0)) {
    *param_2 = 0;
    *param_1 = 7;
    return 3;
  }
  iVar2 = FUN_004b3340((int)*param_3);
  if ((iVar2 != 0) || (*param_3 == '-')) {
    iVar2 = FUN_004b31fd(param_3);
    *param_2 = iVar2;
    *param_1 = 7;
    return 3;
  }
  uVar8 = 0xffffffff;
  pcVar3 = param_3;
  do {
    if (uVar8 == 0) break;
    uVar8 = uVar8 - 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  if (*param_3 != '\"') {
    return 2;
  }
  if (param_3[1] == '\0') {
    return 2;
  }
  if (param_3[~uVar8 - 2] != '\"') {
    return 2;
  }
  param_3[~uVar8 - 2] = '\0';
  iVar2 = 0;
  if (0 < DAT_00546db8) {
    puVar9 = &DAT_00545db4;
    do {
      iVar4 = __strcmpi((char *)*puVar9,param_3 + 1);
      if (iVar4 == 0) goto LAB_004412ef;
      iVar2 = iVar2 + 1;
      puVar9 = puVar9 + 1;
    } while (iVar2 < DAT_00546db8);
  }
  if (0x3ff < DAT_00546db8) {
    thunk_FUN_0042ec60(s_FATAL__Too_many_Text_symbols__004d2340);
  }
  uVar5 = thunk_FUN_0049a270(param_3 + 1,0x660,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
  (&DAT_00545db4)[DAT_00546db8] = uVar5;
  iVar2 = DAT_00546db8;
  DAT_00546db8 = DAT_00546db8 + 1;
LAB_004412ef:
  *param_2 = iVar2;
  *param_1 = 6;
  return 3;
}

