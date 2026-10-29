/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004beee3 FUN_004beee3
 * Signature and identifiers may be inferred. Body: 004beee3-004bf069
 * Decompiler message: 
 */

undefined4 FUN_004beee3(char *param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  int *piVar3;
  size_t sVar4;
  void *pvVar5;
  int *piVar6;
  bool bVar7;
  
  if (param_1 == (char *)0x0) {
    return 0xffffffff;
  }
  pcVar1 = (char *)FUN_004c0855(param_1,0x3d);
  if (pcVar1 == (char *)0x0) {
    return 0xffffffff;
  }
  if (param_1 == pcVar1) {
    return 0xffffffff;
  }
  bVar7 = pcVar1[1] == '\0';
  if (DAT_00647be4 == DAT_00647be8) {
    DAT_00647be4 = (int *)FUN_004bf0c2(DAT_00647be4);
  }
  if (DAT_00647be4 == (int *)0x0) {
    if ((param_2 == 0) || (DAT_00647bec == (undefined4 *)0x0)) {
      if (bVar7) {
        return 0;
      }
      DAT_00647be4 = _malloc(4);
      if (DAT_00647be4 == (int *)0x0) {
        return 0xffffffff;
      }
      *DAT_00647be4 = 0;
      if (DAT_00647bec == (undefined4 *)0x0) {
        DAT_00647bec = _malloc(4);
        if (DAT_00647bec == (undefined4 *)0x0) {
          return 0xffffffff;
        }
        *DAT_00647bec = 0;
      }
    }
    else {
      iVar2 = FUN_004b9895();
      if (iVar2 != 0) {
        return 0xffffffff;
      }
    }
  }
  piVar3 = DAT_00647be4;
  iVar2 = FUN_004bf06a(param_1,(int)pcVar1 - (int)param_1);
  if ((iVar2 < 0) || (*piVar3 == 0)) {
    if (bVar7) {
      return 0;
    }
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    piVar3 = (int *)FUN_004c05b5(piVar3,iVar2 * 4 + 8);
    if (piVar3 == (int *)0x0) {
      return 0xffffffff;
    }
    piVar3[iVar2] = (int)param_1;
    piVar3[iVar2 + 1] = 0;
  }
  else {
    if (!bVar7) {
      piVar3[iVar2] = (int)param_1;
      goto LAB_004bf017;
    }
    piVar6 = piVar3 + iVar2;
    FUN_004b5353(piVar3[iVar2]);
    for (; *piVar6 != 0; piVar6 = piVar6 + 1) {
      iVar2 = iVar2 + 1;
      *piVar6 = piVar6[1];
    }
    piVar3 = (int *)FUN_004c05b5(piVar3,iVar2 << 2);
    if (piVar3 == (int *)0x0) goto LAB_004bf017;
  }
  DAT_00647be4 = piVar3;
LAB_004bf017:
  if (param_2 != 0) {
    sVar4 = _strlen(param_1);
    pvVar5 = _malloc(sVar4 + 2);
    if (pvVar5 != (void *)0x0) {
      FUN_004b9910(pvVar5,param_1);
      pcVar1[(int)pvVar5 - (int)param_1] = '\0';
      CallDLL(pvVar5,~-(uint)bVar7 & (uint)(pcVar1 + ((int)pvVar5 - (int)param_1) + 1));
      FUN_004b5353(pvVar5);
    }
  }
  return 0;
}

