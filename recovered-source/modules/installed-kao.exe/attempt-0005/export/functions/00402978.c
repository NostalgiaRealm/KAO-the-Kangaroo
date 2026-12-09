/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402978 thunk_FUN_0041bc60
 * Signature and identifiers may be inferred. Body: 00402978-0040297c
 * Decompiler message: 
 */

void thunk_FUN_0041bc60(undefined4 param_1)

{
  char cVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  char acStack_24 [36];
  
  thunk_FUN_0042ebd0(s_chkpnt_LoadState__i____s_004cf17c,param_1,&DAT_0055a888);
  piVar2 = DAT_0052366c;
  uVar3 = 0xffffffff;
  *DAT_0052366c = 1;
  piVar2[4] = 0;
  piVar2 = DAT_0052366c;
  pcVar5 = &DAT_0055a888;
  do {
    pcVar6 = pcVar5;
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    pcVar6 = pcVar5 + 1;
    cVar1 = *pcVar5;
    pcVar5 = pcVar6;
  } while (cVar1 != '\0');
  uVar3 = ~uVar3;
  pcVar5 = pcVar6 + -uVar3;
  pcVar6 = acStack_24;
  for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
    pcVar5 = pcVar5 + 4;
    pcVar6 = pcVar6 + 4;
  }
  for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *pcVar6 = *pcVar5;
    pcVar5 = pcVar5 + 1;
    pcVar6 = pcVar6 + 1;
  }
  thunk_FUN_00418140(acStack_24,0x21);
  thunk_FUN_00418140(&DAT_00557d3c,4);
  if (*piVar2 == 1) {
    thunk_FUN_004a4cf0(DAT_00557d3c);
  }
  thunk_FUN_004922e0(piVar2);
  thunk_FUN_004ac1d0(piVar2);
  thunk_FUN_0046d2f0(piVar2,param_1);
  thunk_FUN_0040ef50(piVar2);
  thunk_FUN_00443620(piVar2);
  thunk_FUN_00429bf0(piVar2);
  thunk_FUN_0041b0f0(piVar2);
  thunk_FUN_0043d260(piVar2);
  thunk_FUN_004a0a80(piVar2);
  thunk_FUN_0045c340(piVar2);
  *DAT_0052366c = 0;
  DAT_0052365c = DAT_00557d3c;
  return;
}

