// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004023b5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004594f0(void)

{
  char *pcVar1;
  int *piVar2;
  char cVar3;
  undefined1 *puVar4;
  int iVar5;
  int *piVar6;
  char in_stack_0000002c;
  
  FUN_004b3b20();
  __strcmpi((char *)&DAT_0055a1dc,&DAT_004d5ff4);
  if (*(int *)(DAT_0055ac40 + 0xc) != 10) {
    iVar5 = DAT_0055ac40 + 8;
    do {
      thunk_FUN_00451800();
      puVar4 = &stack0x0000002c;
      cVar3 = in_stack_0000002c;
      while (cVar3 != '\0') {
        pcVar1 = puVar4 + 1;
        puVar4 = puVar4 + 1;
        cVar3 = *pcVar1;
      }
      __ftol();
      piVar6 = (int *)(iVar5 + 0x38);
      iVar5 = iVar5 + 0x34;
    } while (*piVar6 != 10);
  }
  if (*(int *)(DAT_0055ac40 + 0xc) != 10) {
    piVar6 = (int *)(DAT_0055ac40 + 0x14);
    do {
      iVar5 = piVar6[-2];
      if (iVar5 == 2) {
        if ((*piVar6 < 0) || (0xd < *piVar6)) {
          thunk_FUN_0042ec60();
        }
        thunk_FUN_00451800();
        __ftol();
        thunk_FUN_00457bf0();
        thunk_FUN_00457bf0();
      }
      else if ((iVar5 == 4) || (iVar5 == 5)) {
        thunk_FUN_00451800();
        __ftol();
        thunk_FUN_00457bf0();
        (*DAT_005ccda8)();
        thunk_FUN_00493ab0();
        thunk_FUN_00493ab0();
        (*DAT_005ccda8)();
      }
      else if (iVar5 == 8) {
        thunk_FUN_00451800();
        __ftol();
        thunk_FUN_00457bf0();
        thunk_FUN_00451800();
        thunk_FUN_00457bf0();
      }
      else if (iVar5 == 7) {
        thunk_FUN_00451800();
        __ftol();
        thunk_FUN_00457bf0();
        thunk_FUN_00451800();
        thunk_FUN_00457bf0();
      }
      else if (iVar5 == 3) {
        if ((*piVar6 < 0) || (9 < *piVar6)) {
          thunk_FUN_0042ec60();
        }
        iVar5 = *piVar6;
        thunk_FUN_00451800();
        if ((&DAT_00644f78)[iVar5 * 0x11] != 0) {
          thunk_FUN_00451800();
        }
        __ftol();
        thunk_FUN_00457bf0();
      }
      else {
        thunk_FUN_00451800();
        __ftol();
        thunk_FUN_00457bf0();
      }
      puVar4 = &stack0x0000002c;
      cVar3 = in_stack_0000002c;
      while (cVar3 != '\0') {
        pcVar1 = puVar4 + 1;
        puVar4 = puVar4 + 1;
        cVar3 = *pcVar1;
      }
      __ftol();
      piVar2 = piVar6 + 0xb;
      piVar6 = piVar6 + 0xd;
    } while (*piVar2 != 10);
  }
  return;
}


