/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ba138 FUN_004ba138
 * Signature and identifiers may be inferred. Body: 004ba138-004ba27f
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

int FUN_004ba138(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  char local_1230 [4240];
  char local_1a0 [260];
  undefined4 local_9c;
  uint local_98;
  int local_8c;
  undefined4 local_8;
  
  local_8 = 0x4ba145;
  local_9c = 0x94;
  iVar2 = CallDLL(&local_9c);
  if (((iVar2 == 0) || (local_8c != 2)) || (local_98 < 5)) {
    iVar2 = CallDLL("__MSVCRT_HEAP_SELECT",local_1230,0x1090);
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
      iVar2 = _strncmp("__GLOBAL_HEAP_SELECTED",local_1230,0x16);
      if (iVar2 == 0) {
        pcVar3 = local_1230;
      }
      else {
        CallDLL(0,local_1a0,0x104);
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
        pcVar4 = pcVar3;
        while (cVar1 != '\0') {
          if (*pcVar4 == ';') {
            *pcVar4 = '\0';
          }
          else {
            pcVar4 = pcVar4 + 1;
          }
          cVar1 = *pcVar4;
        }
        iVar2 = FUN_004b50f5(pcVar3,0,10);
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
    FUN_004ba10b(&local_8);
    iVar2 = 3 - (uint)((byte)local_8 < 6);
  }
  else {
    iVar2 = 1;
  }
  return iVar2;
}

