// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00408570

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00408570(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int local_28;
  float local_24;
  int local_20;
  undefined1 local_1c [28];
  
  iVar3 = 0;
  if (0 < DAT_00513c30) {
    piVar2 = &DAT_00513d64;
    do {
      thunk_FUN_0043ca00(iVar3,piVar2[-0x2a],piVar2[-0x29]);
      thunk_FUN_004a3ca0(piVar2[-0x2a],piVar2[-0x29]);
      thunk_FUN_004a3ab0(&local_28,iVar3);
      local_24 = local_24 + _DAT_004c7134;
      if ((piVar2[-1] != 0) && (*piVar2 != 1)) {
        local_28 = piVar2[-0x47];
        local_24 = (float)piVar2[-0x46];
        local_20 = piVar2[-0x45];
        iVar1 = thunk_FUN_00444d60(&local_28,local_1c,1,0);
        if (iVar1 != 0) {
          piVar2[-0x46] = (int)local_24;
        }
      }
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 0xb8;
    } while (iVar3 < DAT_00513c30);
  }
  return;
}


