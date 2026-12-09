/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040155f thunk_FUN_004b18e0
 * Signature and identifiers may be inferred. Body: 0040155f-00401563
 * Decompiler message: 
 */

void thunk_FUN_004b18e0(void)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  
  thunk_FUN_0042ebd0(s_UnselectNextLevel_004e0660);
  uVar2 = DAT_006473c0;
  if (DAT_0055819c + 2U < DAT_006473c0) {
    DAT_0055819c = DAT_0055819c + 1;
    DAT_006473c4 = DAT_0055819c;
    (&DAT_00645264)[DAT_0055819c * 0x44] = 1;
  }
  if ((DAT_004d2d48 != 1) && (DAT_00647340 == 0)) {
    iVar1 = uVar2 - 1;
    iVar4 = 0;
    if (0 < iVar1) {
      piVar3 = &DAT_00645300;
      do {
        if (piVar3[-0x27] == 0) {
          return;
        }
        if ((uint)(piVar3[-3] + *piVar3) < (uint)piVar3[(DAT_004d2d48 != 2) - 0x19]) {
          return;
        }
        iVar4 = iVar4 + 1;
        piVar3 = piVar3 + 0x44;
      } while (iVar4 < iVar1);
    }
    DAT_006473c4 = uVar2 - 1;
    (&DAT_00645264)[DAT_006473c4 * 0x44] = 1;
  }
  return;
}

