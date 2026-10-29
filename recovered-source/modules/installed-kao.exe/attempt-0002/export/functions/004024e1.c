/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024e1 thunk_FUN_0041b3e0
 * Signature and identifiers may be inferred. Body: 004024e1-004024e5
 * Decompiler message: 
 */

void thunk_FUN_0041b3e0(int *param_1,undefined4 param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  char *pcVar5;
  char acStack_24 [36];
  
  uVar2 = 0xffffffff;
  pcVar4 = &DAT_0055a888;
  do {
    pcVar5 = pcVar4;
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    pcVar5 = pcVar4 + 1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar5;
  } while (cVar1 != '\0');
  uVar2 = ~uVar2;
  pcVar4 = pcVar5 + -uVar2;
  pcVar5 = acStack_24;
  for (uVar3 = uVar2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined4 *)pcVar5 = *(undefined4 *)pcVar4;
    pcVar4 = pcVar4 + 4;
    pcVar5 = pcVar5 + 4;
  }
  for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *pcVar5 = *pcVar4;
    pcVar4 = pcVar4 + 1;
    pcVar5 = pcVar5 + 1;
  }
  thunk_FUN_00418140(acStack_24,0x21);
  thunk_FUN_00418140(&DAT_00557d3c,4);
  if (*param_1 == 1) {
    thunk_FUN_004a4cf0(DAT_00557d3c);
  }
  thunk_FUN_004922e0(param_1);
  thunk_FUN_004ac1d0(param_1);
  thunk_FUN_0046d2f0(param_1,param_2);
  thunk_FUN_0040ef50(param_1);
  thunk_FUN_00443620(param_1);
  thunk_FUN_00429bf0(param_1);
  thunk_FUN_0041b0f0(param_1);
  thunk_FUN_0043d260(param_1);
  thunk_FUN_004a0a80(param_1);
  thunk_FUN_0045c340(param_1);
  return;
}

