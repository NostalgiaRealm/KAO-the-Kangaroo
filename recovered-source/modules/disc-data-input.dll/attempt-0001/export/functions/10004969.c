/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10004969 FUN_10004969
 * Signature and identifiers may be inferred. Body: 10004969-100049dd
 * Decompiler message: 
 */

void FUN_10004969(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = 0;
  if (0 < DAT_1000ac34) {
    puVar2 = (undefined4 *)((int)DAT_1000ac38 + 0xc);
    do {
      VirtualFree((LPVOID)*puVar2,0x100000,0x4000);
      VirtualFree((LPVOID)*puVar2,0,0x8000);
      HeapFree(DAT_1000ac3c,0,(LPVOID)puVar2[1]);
      puVar2 = puVar2 + 5;
      iVar1 = iVar1 + 1;
    } while (iVar1 < DAT_1000ac34);
  }
  HeapFree(DAT_1000ac3c,0,DAT_1000ac38);
  HeapDestroy(DAT_1000ac3c);
  return;
}

