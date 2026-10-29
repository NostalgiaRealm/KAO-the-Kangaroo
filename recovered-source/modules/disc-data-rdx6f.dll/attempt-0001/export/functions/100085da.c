/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100085da FUN_100085da
 * Signature and identifiers may be inferred. Body: 100085da-10008681
 * Decompiler message: 
 */

void FUN_100085da(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  if (DAT_100e06bc == 3) {
    iVar1 = 0;
    if (0 < DAT_100e06a0) {
      puVar2 = (undefined4 *)((int)DAT_100e06a4 + 0xc);
      do {
        VirtualFree((LPVOID)*puVar2,0x100000,0x4000);
        VirtualFree((LPVOID)*puVar2,0,0x8000);
        HeapFree(DAT_100e06ac,0,(LPVOID)puVar2[1]);
        puVar2 = puVar2 + 5;
        iVar1 = iVar1 + 1;
      } while (iVar1 < DAT_100e06a0);
    }
    HeapFree(DAT_100e06ac,0,DAT_100e06a4);
  }
  else if (DAT_100e06bc == 2) {
    ppuVar3 = &PTR_LOOP_1001e8e0;
    do {
      if (ppuVar3[4] != (undefined *)0x0) {
        VirtualFree(ppuVar3[4],0,0x8000);
      }
      ppuVar3 = (undefined **)*ppuVar3;
    } while (ppuVar3 != &PTR_LOOP_1001e8e0);
  }
  HeapDestroy(DAT_100e06ac);
  return;
}

