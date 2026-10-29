/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005186 FUN_10005186
 * Signature and identifiers may be inferred. Body: 10005186-10005236
 * Decompiler message: 
 */

undefined4 * FUN_10005186(void)

{
  undefined4 *puVar1;
  LPVOID pvVar2;
  
  if (DAT_1000ac34 == DAT_1000ac24) {
    pvVar2 = HeapReAlloc(DAT_1000ac3c,0,DAT_1000ac38,(DAT_1000ac24 * 5 + 0x50) * 4);
    if (pvVar2 == (LPVOID)0x0) {
      return (undefined4 *)0x0;
    }
    DAT_1000ac24 = DAT_1000ac24 + 0x10;
    DAT_1000ac38 = pvVar2;
  }
  puVar1 = (undefined4 *)((int)DAT_1000ac38 + DAT_1000ac34 * 0x14);
  pvVar2 = HeapAlloc(DAT_1000ac3c,8,0x41c4);
  puVar1[4] = pvVar2;
  if (pvVar2 != (LPVOID)0x0) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,0x100000,0x2000,4);
    puVar1[3] = pvVar2;
    if (pvVar2 != (LPVOID)0x0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_1000ac34 = DAT_1000ac34 + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    HeapFree(DAT_1000ac3c,0,(LPVOID)puVar1[4]);
  }
  return (undefined4 *)0x0;
}

