// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402838

char * thunk_FUN_0042ef00(char *param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  
  if (*param_1 == '\0') {
    return param_1;
  }
  iVar2 = FUN_004b3395(*param_1);
  while (iVar2 != 0) {
    param_1 = param_1 + 1;
    iVar2 = FUN_004b3395(*param_1);
  }
  uVar3 = 0xffffffff;
  pcVar4 = param_1;
  do {
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  pcVar4 = param_1 + (~uVar3 - 1);
  while ((param_1 < pcVar4 && (iVar2 = FUN_004b3395(pcVar4[-1]), iVar2 != 0))) {
    pcVar4 = pcVar4 + -1;
  }
  *pcVar4 = '\0';
  return param_1;
}


