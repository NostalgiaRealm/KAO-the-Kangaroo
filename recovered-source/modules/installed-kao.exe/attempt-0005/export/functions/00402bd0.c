/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402bd0 thunk_FUN_0041b4c0
 * Signature and identifiers may be inferred. Body: 00402bd0-00402bd4
 * Decompiler message: 
 */

void thunk_FUN_0041b4c0(char *param_1)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  undefined4 *puVar7;
  char *pcVar8;
  char acStack_24 [36];
  
  puVar7 = &DAT_00523378;
  for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  *(undefined1 *)puVar7 = 0;
  _strncpy((char *)&DAT_00523378,param_1,0x20);
  DAT_00523668 = DAT_0052366c;
  DAT_00523664 = (int *)thunk_FUN_0049a380(0x14,0x57,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  if (DAT_00523664 == (int *)0x0) {
    DAT_00523664 = (int *)0x0;
  }
  else {
    *DAT_00523664 = 0;
    DAT_00523664[1] = 0;
    DAT_00523664[2] = 0;
    DAT_00523664[3] = 0;
    DAT_00523664[4] = 0;
  }
  DAT_0052366c = DAT_00523664;
  thunk_FUN_0042ebd0(s_chkpnt_SaveState__i____s_004cf15c,0,&DAT_0055a888);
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
  piVar2 = DAT_0052366c;
  *DAT_0052366c = 2;
  thunk_FUN_004182d0();
  uVar4 = 0xffffffff;
  piVar2[3] = 0;
  piVar2[4] = 0;
  piVar2 = DAT_0052366c;
  pcVar6 = &DAT_0055a888;
  do {
    pcVar8 = pcVar6;
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    pcVar8 = pcVar6 + 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar8;
  } while (cVar1 != '\0');
  uVar4 = ~uVar4;
  pcVar6 = pcVar8 + -uVar4;
  pcVar8 = acStack_24;
  for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    *(undefined4 *)pcVar8 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
    pcVar8 = pcVar8 + 4;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *pcVar8 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar8 = pcVar8 + 1;
  }
  thunk_FUN_00418140(acStack_24,0x21);
  thunk_FUN_00418140(&DAT_00557d3c,4);
  if (*piVar2 == 1) {
    thunk_FUN_004a4cf0(DAT_00557d3c);
  }
  thunk_FUN_004922e0(piVar2);
  thunk_FUN_004ac1d0(piVar2);
  thunk_FUN_0046d2f0(piVar2,1);
  thunk_FUN_0040ef50(piVar2);
  thunk_FUN_00443620(piVar2);
  thunk_FUN_00429bf0(piVar2);
  thunk_FUN_0041b0f0(piVar2);
  thunk_FUN_0043d260(piVar2);
  thunk_FUN_004a0a80(piVar2);
  thunk_FUN_0045c340(piVar2);
  piVar2 = DAT_0052366c;
  iVar3 = DAT_0052366c[4];
  *DAT_0052366c = 0;
  piVar2[3] = iVar3;
  thunk_FUN_0042ebd0(s_Archive__SaveClose___i_bytes_sto_004cf130,iVar3);
  if (DAT_00523641 != '\0') {
    DAT_00523641 = '\0';
  }
  DAT_00523660 = 1;
  DAT_0052366c = (int *)0x0;
  return;
}

