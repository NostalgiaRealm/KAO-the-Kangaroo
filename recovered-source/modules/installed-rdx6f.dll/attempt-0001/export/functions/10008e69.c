/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10008e69 FUN_10008e69
 * Signature and identifiers may be inferred. Body: 10008e69-10008f19
 * Decompiler message: 
 */

undefined4 * FUN_10008e69(void)

{
  undefined4 *puVar1;
  LPVOID pvVar2;
  
  if (DAT_100e0680 == DAT_100e065c) {
    pvVar2 = HeapReAlloc(DAT_100e068c,0,DAT_100e0684,(DAT_100e065c * 5 + 0x50) * 4);
    if (pvVar2 == (LPVOID)0x0) {
      return (undefined4 *)0x0;
    }
    DAT_100e065c = DAT_100e065c + 0x10;
    DAT_100e0684 = pvVar2;
  }
  puVar1 = (undefined4 *)((int)DAT_100e0684 + DAT_100e0680 * 0x14);
  pvVar2 = HeapAlloc(DAT_100e068c,8,0x41c4);
  puVar1[4] = pvVar2;
  if (pvVar2 != (LPVOID)0x0) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,0x100000,0x2000,4);
    puVar1[3] = pvVar2;
    if (pvVar2 != (LPVOID)0x0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_100e0680 = DAT_100e0680 + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    HeapFree(DAT_100e068c,0,(LPVOID)puVar1[4]);
  }
  return (undefined4 *)0x0;
}

