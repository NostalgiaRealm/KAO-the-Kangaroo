/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040174e thunk_FUN_00441a90
 * Signature and identifiers may be inferred. Body: 0040174e-00401752
 * Decompiler message: 
 */

uint __thiscall thunk_FUN_00441a90(undefined4 param_1,char *param_2)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  char *_Str1;
  int iVar4;
  int iVar5;
  uint *puVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  undefined **ppuVar10;
  uint uVar11;
  uint uVar12;
  
  if (0x1f < DAT_00546db4) {
    thunk_FUN_004a4a50(DAT_0054c07c,s_Fatal_error__Too_many_ifs__004d25a8,param_1);
  }
  uVar12 = 0;
  cVar2 = *param_2;
  while (cVar2 != '\0') {
    pcVar3 = _strchr(param_2,0x2c);
    if (pcVar3 != (char *)0x0) {
      *pcVar3 = '\0';
    }
    _Str1 = (char *)thunk_FUN_0042ef00(param_2);
    uVar7 = 0xffffffff;
    pcVar9 = s_skill_004d25a0;
    do {
      if (uVar7 == 0) break;
      uVar7 = uVar7 - 1;
      cVar2 = *pcVar9;
      pcVar9 = pcVar9 + 1;
    } while (cVar2 != '\0');
    iVar4 = FUN_004c0fb0(_Str1,s_skill_004d25a0,~uVar7 - 1);
    if (iVar4 == 0) {
      uVar7 = 0xffffffff;
      pcVar9 = s_skill_004d25a0;
      do {
        if (uVar7 == 0) break;
        uVar7 = uVar7 - 1;
        cVar2 = *pcVar9;
        pcVar9 = pcVar9 + 1;
      } while (cVar2 != '\0');
      pcVar9 = _Str1 + (~uVar7 - 1);
      cVar2 = _Str1[~uVar7 - 1];
      while (cVar2 != '\0') {
        if ((cVar2 < '0') || ('3' < cVar2)) {
          thunk_FUN_0043ffd0(s_Invalid_skill_name___s___004d2580,_Str1);
        }
        else {
          uVar12 = uVar12 | 1 << (cVar2 - 0x30U & 0x1f);
        }
        pcVar1 = pcVar9 + 1;
        pcVar9 = pcVar9 + 1;
        cVar2 = *pcVar1;
      }
    }
    else {
      iVar4 = 0;
      ppuVar10 = &PTR_DAT_004d1498;
      do {
        iVar5 = __strcmpi(_Str1,*ppuVar10);
        if (iVar5 == 0) break;
        ppuVar10 = ppuVar10 + 2;
        iVar4 = iVar4 + 1;
      } while (ppuVar10 < &DAT_004d14b8);
      if (iVar4 == 4) {
        thunk_FUN_0043ffd0(s_Invalid_skill_name___s___004d2580,_Str1);
      }
      uVar12 = uVar12 | *(uint *)(iVar4 * 8 + 0x4d149c);
    }
    if (pcVar3 == (char *)0x0) break;
    param_2 = pcVar3 + 1;
    cVar2 = pcVar3[1];
  }
  uVar7 = DAT_00546db4;
  uVar11 = 0xffffffff;
  iVar8 = DAT_00546db4 + 1;
  iVar4 = DAT_00546db4 * 3;
  iVar5 = DAT_00546db4 * 3;
  DAT_00546db4 = iVar8;
  (&DAT_00549ee4)[iVar5] = *(undefined4 *)(DAT_0054c07c + 4);
  (&DAT_00549ee0)[iVar4] = uVar12;
  (&DAT_00549ee8)[uVar7 * 3] = 0;
  if (iVar8 != 0) {
    puVar6 = &DAT_00549ee0;
    iVar4 = DAT_00546db4;
    do {
      uVar12 = *puVar6;
      if (puVar6[2] != 0) {
        uVar12 = ~uVar12;
      }
      uVar11 = uVar11 & uVar12;
      puVar6 = puVar6 + 3;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  if ((uVar11 & 0xf) == 0) {
    thunk_FUN_0043ffd0(s_dead_code_after_IF_004d2568);
  }
  return uVar11 & 0xf;
}

