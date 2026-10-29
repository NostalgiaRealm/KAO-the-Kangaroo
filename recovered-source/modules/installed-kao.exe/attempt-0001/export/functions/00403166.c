/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403166 thunk_FUN_0041b7e0
 * Signature and identifiers may be inferred. Body: 00403166-0040316a
 * Decompiler message: 
 */

void thunk_FUN_0041b7e0(void)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  undefined4 auStack_24 [9];
  
  iVar3 = (int)DAT_0052366c;
  pcVar8 = &stack0xffffffd8;
  if (DAT_0052366c != (int *)0x0) {
    thunk_FUN_004182d0();
    thunk_FUN_0049a740(iVar3,0x5e,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  DAT_0052366c = DAT_00523664;
  thunk_FUN_0042ebd0(s_chkpnt_LoadState__i____s_004cf17c,1,&DAT_0055a888);
  piVar2 = DAT_0052366c;
  uVar4 = 0xffffffff;
  *DAT_0052366c = 1;
  piVar2[4] = 0;
  piVar2 = DAT_0052366c;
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
  for (uVar5 = uVar4 >> 2; pcVar8 = pcVar8 + 4, uVar5 != 0; uVar5 = uVar5 - 1) {
    *(undefined4 *)pcVar8 = *(undefined4 *)pcVar6;
    pcVar6 = pcVar6 + 4;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *pcVar8 = *pcVar6;
    pcVar6 = pcVar6 + 1;
    pcVar8 = pcVar8 + 1;
  }
  thunk_FUN_00418140(auStack_24,0x21);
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
  *DAT_0052366c = 0;
  piVar2 = DAT_00523664;
  DAT_0052365c = DAT_00557d3c;
  if (DAT_00523664 != (int *)0x0) {
    thunk_FUN_004182d0();
    thunk_FUN_0049a740(piVar2,0x5e,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  DAT_00523664 = (int *)0x0;
  DAT_0052366c = (int *)DAT_00523668;
  DAT_00523668 = 0;
  DAT_00523660 = 1;
  return;
}

