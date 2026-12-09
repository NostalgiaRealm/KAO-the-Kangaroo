/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10008df9 FUN_10008df9
 * Signature and identifiers may be inferred. Body: 10008df9-10008ea9
 * Decompiler message: 
 */

undefined4 * FUN_10008df9(void)

{
  undefined4 *puVar1;
  LPVOID pvVar2;
  
  if (DAT_100e06a0 == DAT_100e067c) {
    pvVar2 = HeapReAlloc(DAT_100e06ac,0,DAT_100e06a4,(DAT_100e067c * 5 + 0x50) * 4);
    if (pvVar2 == (LPVOID)0x0) {
      return (undefined4 *)0x0;
    }
    DAT_100e067c = DAT_100e067c + 0x10;
    DAT_100e06a4 = pvVar2;
  }
  puVar1 = (undefined4 *)((int)DAT_100e06a4 + DAT_100e06a0 * 0x14);
  pvVar2 = HeapAlloc(DAT_100e06ac,8,0x41c4);
  puVar1[4] = pvVar2;
  if (pvVar2 != (LPVOID)0x0) {
    pvVar2 = VirtualAlloc((LPVOID)0x0,0x100000,0x2000,4);
    puVar1[3] = pvVar2;
    if (pvVar2 != (LPVOID)0x0) {
      puVar1[2] = 0xffffffff;
      *puVar1 = 0;
      puVar1[1] = 0;
      DAT_100e06a0 = DAT_100e06a0 + 1;
      *(undefined4 *)puVar1[4] = 0xffffffff;
      return puVar1;
    }
    HeapFree(DAT_100e06ac,0,(LPVOID)puVar1[4]);
  }
  return (undefined4 *)0x0;
}

