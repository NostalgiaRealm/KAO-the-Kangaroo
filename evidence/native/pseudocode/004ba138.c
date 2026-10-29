// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004ba138

int FUN_004ba138(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  byte unaff_BL;
  char local_1230 [4240];
  char local_1a0 [260];
  undefined4 local_9c;
  uint local_98;
  int local_8c;
  undefined4 uStackY_28;
  
  FUN_004b3b20();
  local_9c = 0x94;
  iVar2 = CallDLL();
  if (((iVar2 == 0) || (local_8c != 2)) || (local_98 < 5)) {
    iVar2 = CallDLL();
    if (iVar2 != 0) {
      pcVar3 = local_1230;
      while (local_1230[0] != '\0') {
        cVar1 = *pcVar3;
        if (('`' < cVar1) && (cVar1 < '{')) {
          *pcVar3 = cVar1 + -0x20;
        }
        pcVar3 = pcVar3 + 1;
        local_1230[0] = *pcVar3;
      }
      uStackY_28 = 0x4ba1d0;
      iVar2 = _strncmp("__GLOBAL_HEAP_SELECTED",local_1230,0x16);
      if (iVar2 == 0) {
        pcVar3 = local_1230;
      }
      else {
        uStackY_28 = 0x4ba1f2;
        CallDLL();
        pcVar3 = local_1a0;
        while (local_1a0[0] != '\0') {
          cVar1 = *pcVar3;
          if (('`' < cVar1) && (cVar1 < '{')) {
            *pcVar3 = cVar1 + -0x20;
          }
          pcVar3 = pcVar3 + 1;
          local_1a0[0] = *pcVar3;
        }
        pcVar3 = _strstr(local_1230,local_1a0);
      }
      if ((pcVar3 != (char *)0x0) && (pcVar3 = _strchr(pcVar3,0x2c), pcVar3 != (char *)0x0)) {
        pcVar3 = pcVar3 + 1;
        cVar1 = *pcVar3;
        while (cVar1 != '\0') {
          if (*pcVar3 == ';') {
            *pcVar3 = '\0';
          }
          else {
            pcVar3 = pcVar3 + 1;
          }
          cVar1 = *pcVar3;
        }
        uStackY_28 = 0x4ba258;
        iVar2 = FUN_004b50f5();
        if (iVar2 == 2) {
          return 2;
        }
        if (iVar2 == 3) {
          return 3;
        }
        if (iVar2 == 1) {
          return 1;
        }
      }
    }
    FUN_004ba10b();
    iVar2 = 3 - (uint)(unaff_BL < 6);
  }
  else {
    iVar2 = 1;
  }
  return iVar2;
}


