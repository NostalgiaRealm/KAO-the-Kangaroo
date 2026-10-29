/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401fe1 thunk_FUN_004ab130
 * Signature and identifiers may be inferred. Body: 00401fe1-00401fe5
 * Decompiler message: 
 */

void thunk_FUN_004ab130(int param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  
  if ((param_1 == 0) && (uVar3 = 0, DAT_00635768 != 0)) {
    piVar2 = (int *)(DAT_0063576c + 100);
    do {
      if ((piVar2[3] != piVar2[2]) || (piVar2[1] != *piVar2)) {
        thunk_FUN_00451420(piVar2[-0xd] + piVar2[2] * 0x7c,*piVar2,0);
        piVar1 = (int *)(piVar2[-0xd] + 0x10 + piVar2[2] * 0x7c);
        piVar2[-0x18] = *piVar1;
        piVar2[-0x17] = piVar1[1];
        piVar2[-0x16] = piVar1[2];
        piVar2[1] = *piVar2;
        piVar2[3] = piVar2[2];
      }
      piVar2 = piVar2 + 0x28;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_00635768);
  }
  return;
}

