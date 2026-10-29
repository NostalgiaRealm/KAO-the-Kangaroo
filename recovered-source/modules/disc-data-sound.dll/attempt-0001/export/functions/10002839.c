/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10002839 FUN_10002839
 * Signature and identifiers may be inferred. Body: 10002839-100028e9
 * Decompiler message: 
 */

undefined4 * FUN_10002839(void)

{
  undefined4 *puVar1;
  LPVOID pvVar2;
  
  if (DAT_10009568 == DAT_10009558) {
    pvVar2 = HeapReAlloc(DAT_10009570,0,DAT_1000956c,(DAT_10009558 * 5 + 0x50) * 4);
    if (pvVar2 == (LPVOID)0x0) {
      return (undefined4 *)0x0;
    }
    DAT_10009558 = DAT_10009558 + 0x10;
    DAT_1000956c = pvVar2;
  }
  puVar1 = (undefined4 *)((int)DAT_1000956c + DAT_10009568 * 0x14);
  pvVar2 = HeapAlloc(DAT_10009570,8,0x41c4);
  puVar1[4] = pvVar2;
  if (pvVar2 != (LPVOID)0x0) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,0x100000,0x2000,4);
    puVar1[3] = pvVar2;
    if (pvVar2 != (LPVOID)0x0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_10009568 = DAT_10009568 + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    HeapFree(DAT_10009570,0,(LPVOID)puVar1[4]);
  }
  return (undefined4 *)0x0;
}

