// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401546

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00408570(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iStack_28;
  float fStack_24;
  int iStack_20;
  undefined1 auStack_1c [28];
  
  iVar3 = 0;
  if (0 < DAT_00513c30) {
    piVar2 = &DAT_00513d64;
    do {
      thunk_FUN_0043ca00(iVar3,piVar2[-0x2a],piVar2[-0x29]);
      thunk_FUN_004a3ca0(piVar2[-0x2a],piVar2[-0x29]);
      thunk_FUN_004a3ab0(&iStack_28,iVar3);
      fStack_24 = fStack_24 + _DAT_004c7134;
      if ((piVar2[-1] != 0) && (*piVar2 != 1)) {
        iStack_28 = piVar2[-0x47];
        fStack_24 = (float)piVar2[-0x46];
        iStack_20 = piVar2[-0x45];
        iVar1 = thunk_FUN_00444d60(&iStack_28,auStack_1c,1,0);
        if (iVar1 != 0) {
          piVar2[-0x46] = (int)fStack_24;
        }
      }
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 0xb8;
    } while (iVar3 < DAT_00513c30);
  }
  return;
}


