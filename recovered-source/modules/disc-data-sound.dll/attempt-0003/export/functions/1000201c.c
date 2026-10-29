/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 1000201c FUN_1000201c
 * Signature and identifiers may be inferred. Body: 1000201c-10002090
 * Decompiler message: 
 */

void FUN_1000201c(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = 0;
  if (0 < DAT_10009568) {
    puVar2 = (undefined4 *)((int)DAT_1000956c + 0xc);
    do {
      VirtualFree((LPVOID)*puVar2,0x100000,0x4000);
      VirtualFree((LPVOID)*puVar2,0,0x8000);
      HeapFree(DAT_10009570,0,(LPVOID)puVar2[1]);
      puVar2 = puVar2 + 5;
      iVar1 = iVar1 + 1;
    } while (iVar1 < DAT_10009568);
  }
  HeapFree(DAT_10009570,0,DAT_1000956c);
  HeapDestroy(DAT_10009570);
  return;
}

