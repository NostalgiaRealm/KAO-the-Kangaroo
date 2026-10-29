/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024dc thunk_FUN_00443150
 * Signature and identifiers may be inferred. Body: 004024dc-004024e0
 * Decompiler message: 
 */

void thunk_FUN_00443150(void)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (DAT_005495c4 != 0) {
    puVar2 = &DAT_0054a06c;
    uVar1 = DAT_005495c4;
    do {
      if (DAT_00557d3c < (uint)puVar2[-3]) {
        uVar3 = uVar3 + 1;
        puVar2 = puVar2 + 4;
      }
      else {
        (**(code **)(&DAT_004d0f98 + (*(byte *)((int)puVar2 + -7) & 0x7f) * 0xc))
                  (*(undefined2 *)((int)puVar2 + -6),puVar2[-1],*puVar2);
        uVar1 = DAT_005495c4 - 1;
        DAT_005495c4 = uVar1;
        puVar2[-3] = (&DAT_0054a060)[uVar1 * 4];
        puVar2[-2] = (&DAT_0054a064)[uVar1 * 4];
        puVar2[-1] = (&DAT_0054a068)[uVar1 * 4];
        *puVar2 = (&DAT_0054a06c)[uVar1 * 4];
      }
    } while (uVar3 < uVar1);
  }
  return;
}

