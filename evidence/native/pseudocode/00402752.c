// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402752

char * thunk_FUN_0042f010(char *param_1)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  
  pcVar3 = (char *)0x0;
  cVar2 = *param_1;
  while (cVar2 != '\0') {
    if ((cVar2 == '\\') || (cVar2 == '/')) {
      pcVar3 = (char *)0x0;
    }
    else if (cVar2 == '.') {
      pcVar3 = param_1 + 1;
    }
    pcVar1 = param_1 + 1;
    param_1 = param_1 + 1;
    cVar2 = *pcVar1;
  }
  return pcVar3;
}


