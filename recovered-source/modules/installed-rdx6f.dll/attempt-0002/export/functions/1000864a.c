/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000864a FUN_1000864a
 * Signature and identifiers may be inferred. Body: 1000864a-100086f1
 * Decompiler message: 
 */

void FUN_1000864a(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  if (DAT_100e069c == 3) {
    iVar1 = 0;
    if (0 < DAT_100e0680) {
      puVar2 = (undefined4 *)((int)DAT_100e0684 + 0xc);
      do {
        VirtualFree((LPVOID)*puVar2,0x100000,0x4000);
        VirtualFree((LPVOID)*puVar2,0,0x8000);
        HeapFree(DAT_100e068c,0,(LPVOID)puVar2[1]);
        puVar2 = puVar2 + 5;
        iVar1 = iVar1 + 1;
      } while (iVar1 < DAT_100e0680);
    }
    HeapFree(DAT_100e068c,0,DAT_100e0684);
  }
  else if (DAT_100e069c == 2) {
    ppuVar3 = &PTR_LOOP_1001e8e0;
    do {
      if (ppuVar3[4] != (undefined *)0x0) {
        VirtualFree(ppuVar3[4],0,0x8000);
      }
      ppuVar3 = (undefined **)*ppuVar3;
    } while (ppuVar3 != &PTR_LOOP_1001e8e0);
  }
  HeapDestroy(DAT_100e068c);
  return;
}

