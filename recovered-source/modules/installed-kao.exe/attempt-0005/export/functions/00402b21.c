/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b21 thunk_FUN_0041b9a0
 * Signature and identifiers may be inferred. Body: 00402b21-00402b25
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0041b9a0(int param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  undefined4 uStack_98;
  float fStack_94;
  undefined4 uStack_90;
  char acStack_8c [36];
  undefined4 uStack_68;
  float fStack_64;
  undefined4 uStack_60;
  undefined4 uStack_34;
  
  thunk_FUN_0042ebd0(s_chkpnt_SaveState__i____s_004cf15c,param_1,&DAT_0055a888);
  if (DAT_0052366c == (int *)0x0) {
    DAT_0052366c = (int *)thunk_FUN_0049a380(0x14,0x57,s_c__tate_tatuator_denis_ainc_safe_004cd338);
    if (DAT_0052366c == (int *)0x0) {
      DAT_0052366c = (int *)0x0;
    }
    else {
      *DAT_0052366c = 0;
      DAT_0052366c[1] = 0;
      DAT_0052366c[2] = 0;
      DAT_0052366c[3] = 0;
      DAT_0052366c[4] = 0;
    }
  }
  piVar3 = DAT_0052366c;
  *DAT_0052366c = 2;
  thunk_FUN_004182d0();
  uVar4 = 0xffffffff;
  piVar3[3] = 0;
  piVar3[4] = 0;
  piVar3 = DAT_0052366c;
  pcVar6 = &DAT_0055a888;
  do {
    pcVar7 = pcVar6;
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    pcVar7 = pcVar6 + 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar7;
  } while (cVar1 != '\0');
  uVar4 = ~uVar4;
  pcVar6 = pcVar7 + -uVar4;
  pcVar7 = acStack_8c;
  for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *pcVar7 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar7 = pcVar7 + 1;
  }
  thunk_FUN_00418140(acStack_8c,0x21);
  thunk_FUN_00418140(&DAT_00557d3c,4);
  if (*piVar3 == 1) {
    thunk_FUN_004a4cf0(DAT_00557d3c);
  }
  thunk_FUN_004922e0(piVar3);
  thunk_FUN_004ac1d0(piVar3);
  thunk_FUN_0046d2f0(piVar3,1);
  thunk_FUN_0040ef50(piVar3);
  thunk_FUN_00443620(piVar3);
  thunk_FUN_00429bf0(piVar3);
  thunk_FUN_0041b0f0(piVar3);
  thunk_FUN_0043d260(piVar3);
  thunk_FUN_004a0a80(piVar3);
  thunk_FUN_0045c340(piVar3);
  piVar3 = DAT_0052366c;
  iVar2 = DAT_0052366c[4];
  *DAT_0052366c = 0;
  piVar3[3] = iVar2;
  thunk_FUN_0042ebd0(s_Archive__SaveClose___i_bytes_sto_004cf130,iVar2);
  if (param_1 == 0) {
    if (DAT_00523641 != '\0') {
      DAT_00523641 = '\0';
    }
  }
  else if (0 < DAT_00566b74) {
    uStack_68 = DAT_00578d24;
    uStack_34 = 0xfe;
    fStack_64 = DAT_00578d28;
    uStack_60 = DAT_00578d2c;
    thunk_FUN_004764e0(0xf,&uStack_68,0,0);
    _DAT_0052361c = DAT_00578d28 + 120.0;
    uStack_98 = DAT_00578d24;
    _DAT_00523618 = DAT_00578d24;
    uStack_90 = DAT_00578d2c;
    DAT_00523641 = '\x01';
    _DAT_00523620 = DAT_00578d2c;
    DAT_00523628 = 0xb;
    DAT_00523643 = 0;
    fStack_94 = _DAT_0052361c;
    DAT_00523640 = thunk_FUN_00444650(&uStack_98);
    DAT_0052363c = fStack_94;
    if (DAT_00578d58 == 0) {
      DAT_00523660 = 1;
      DAT_00566b74 = DAT_00566b74 + -1;
      return;
    }
  }
  DAT_00523660 = 1;
  return;
}

