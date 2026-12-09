/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ba2dd gap_routine_004ba2dd
 * Signature and identifiers may be inferred. Body: 004ba2dd-004ba384
 * Decompiler message: 
 */

void gap_routine_004ba2dd(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  if (DAT_00648128 == 3) {
    iVar1 = 0;
    if (0 < DAT_0064810c) {
      puVar2 = (undefined4 *)((int)DAT_00648110 + 0xc);
      do {
        VirtualFree((LPVOID)*puVar2,0x100000,0x4000);
        VirtualFree((LPVOID)*puVar2,0,0x8000);
        HeapFree(DAT_00648118,0,(LPVOID)puVar2[1]);
        puVar2 = puVar2 + 5;
        iVar1 = iVar1 + 1;
      } while (iVar1 < DAT_0064810c);
    }
    HeapFree(DAT_00648118,0,DAT_00648110);
  }
  else if (DAT_00648128 == 2) {
    ppuVar3 = &PTR_LOOP_004e0e88;
    do {
      if (ppuVar3[4] != (undefined *)0x0) {
        CallDLL(ppuVar3[4],0,0x8000);
      }
      ppuVar3 = (undefined **)*ppuVar3;
    } while (ppuVar3 != &PTR_LOOP_004e0e88);
  }
  CallDLL(DAT_00648118);
  return;
}

