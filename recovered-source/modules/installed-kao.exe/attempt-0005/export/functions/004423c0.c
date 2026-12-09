/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004423c0 FUN_004423c0
 * Signature and identifiers may be inferred. Body: 004423c0-00442670
 * Decompiler message: 
 */

int FUN_004423c0(undefined4 *param_1,char *param_2)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 *puVar8;
  char cVar9;
  uint uVar10;
  char *pcVar11;
  int iVar12;
  undefined1 *local_70c;
  int local_708;
  undefined1 local_700 [1792];
  
  cVar9 = *param_2;
  local_708 = 0;
  iVar12 = 0;
  if (cVar9 == '\0') {
LAB_0044261e:
    uVar6 = thunk_FUN_0049a450(local_700,iVar12 * 0x1c,0x7a8,
                               s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
    *param_1 = uVar6;
    DAT_0054c074 = DAT_0054c074 + 1;
    DAT_0054c078 = DAT_0054c078 + iVar12 * 0x1c;
    return iVar12;
  }
  local_70c = local_700;
LAB_004423e9:
  pcVar1 = param_2;
  iVar12 = local_708;
  if (local_708 != 0x40) {
    while ((cVar9 != '\0' && (cVar9 != '('))) {
      cVar9 = pcVar1[1];
      pcVar1 = pcVar1 + 1;
    }
    cVar9 = *pcVar1;
    while ((cVar9 != '\0' && (cVar9 != ')'))) {
      pcVar11 = pcVar1 + 1;
      pcVar1 = pcVar1 + 1;
      cVar9 = *pcVar11;
    }
    pcVar1 = _strchr(pcVar1,0x2c);
    if (pcVar1 != (char *)0x0) {
      *pcVar1 = '\0';
    }
    pcVar2 = (char *)thunk_FUN_0042ef00(param_2);
    uVar10 = 0xffffffff;
    pcVar11 = pcVar2;
    do {
      if (uVar10 == 0) break;
      uVar10 = uVar10 - 1;
      cVar9 = *pcVar11;
      pcVar11 = pcVar11 + 1;
    } while (cVar9 != '\0');
    for (pcVar11 = pcVar2 + (~uVar10 - 1); (pcVar2 < pcVar11 && (pcVar11[-1] != ')'));
        pcVar11 = pcVar11 + -1) {
    }
    iVar3 = FUN_004b3395(*pcVar11);
    while (iVar3 != 0) {
      pcVar11 = pcVar11 + 1;
      iVar3 = FUN_004b3395(*pcVar11);
    }
    *(undefined4 *)(local_70c + 0xc) = 0;
    *(undefined4 *)(local_70c + 0x10) = 0;
    *(undefined4 *)(local_70c + 0x14) = 0;
    *(undefined4 *)(local_70c + 0x18) = 0;
    if (*pcVar11 == ':') {
      *pcVar11 = '\0';
      iVar3 = 0;
      while (pcVar4 = (char *)thunk_FUN_0042ef00(pcVar11 + 1), *pcVar4 != '\0') {
        if (iVar3 == 4) {
          thunk_FUN_0043ffd0(s_too_many_delay_params_004d2710);
        }
        pcVar11 = _strchr(pcVar4,0x3a);
        if (pcVar11 == (char *)0x0) {
          pcVar4 = (char *)thunk_FUN_0042ef00(pcVar4);
          uVar10 = 0xffffffff;
          uVar6 = 0;
          pcVar11 = pcVar4;
          goto code_r0x00442553;
        }
        *pcVar11 = '\0';
        pcVar5 = (char *)thunk_FUN_0042ef00(pcVar4);
        uVar10 = 0xffffffff;
        uVar6 = 0;
        pcVar4 = pcVar5;
        do {
          if (uVar10 == 0) break;
          uVar10 = uVar10 - 1;
          cVar9 = *pcVar4;
          pcVar4 = pcVar4 + 1;
        } while (cVar9 != '\0');
        if (~uVar10 != 1) {
          iVar7 = FUN_004b4765((int)pcVar5[~uVar10 - 2]);
          if (iVar7 == 0x73) {
            FUN_004b4710();
            uVar6 = __ftol();
          }
          else {
            uVar6 = FUN_004b31fd(pcVar5);
          }
        }
        *(undefined4 *)(local_70c + iVar3 * 4 + 0xc) = uVar6;
        iVar3 = iVar3 + 1;
      }
      goto LAB_0044259b;
    }
    goto LAB_004425c6;
  }
  thunk_FUN_0043ffd0(s_More_than__i_Rcommands_in_line__004d26e8,0x40);
  goto LAB_0044261e;
  while( true ) {
    uVar10 = uVar10 - 1;
    cVar9 = *pcVar11;
    pcVar11 = pcVar11 + 1;
    if (cVar9 == '\0') break;
code_r0x00442553:
    if (uVar10 == 0) break;
  }
  if (~uVar10 != 1) {
    iVar7 = FUN_004b4765((int)pcVar4[~uVar10 - 2]);
    if (iVar7 == 0x73) {
      FUN_004b4710();
      uVar6 = __ftol();
    }
    else {
      uVar6 = FUN_004b31fd(pcVar4);
    }
  }
  *(undefined4 *)(local_70c + iVar3 * 4 + 0xc) = uVar6;
  iVar3 = iVar3 + 1;
LAB_0044259b:
  if ((0 < iVar3) && (iVar3 < 4)) {
    iVar7 = 4 - iVar3;
    puVar8 = (undefined4 *)(local_70c + iVar3 * 4 + 0xc);
    do {
      *puVar8 = puVar8[-1];
      puVar8 = puVar8 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
LAB_004425c6:
  iVar3 = thunk_FUN_00440950(local_70c,pcVar2,&DAT_004d0f90,0x5f);
  if (iVar3 == 2) goto LAB_0044261e;
  if (iVar3 == 3) {
    local_708 = local_708 + 1;
    local_70c = local_70c + 0x1c;
  }
  iVar12 = local_708;
  if (pcVar1 == (char *)0x0) goto LAB_0044261e;
  cVar9 = pcVar1[1];
  param_2 = pcVar1 + 1;
  if (cVar9 == '\0') goto LAB_0044261e;
  goto LAB_004423e9;
}

