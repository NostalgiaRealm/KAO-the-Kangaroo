/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000eb3a FUN_1000eb3a
 * Signature and identifiers may be inferred. Body: 1000eb3a-1000ebe0
 * Decompiler message: 
 */

uint __cdecl FUN_1000eb3a(HANDLE param_1,uint param_2)

{
  DWORD DVar1;
  uint uVar2;
  DWORD *pDVar3;
  byte bVar4;
  
  bVar4 = 0;
  if ((param_2 & 8) != 0) {
    bVar4 = 0x20;
  }
  if ((param_2 & 0x4000) != 0) {
    bVar4 = bVar4 | 0x80;
  }
  if ((param_2 & 0x80) != 0) {
    bVar4 = bVar4 | 0x10;
  }
  DVar1 = GetFileType(param_1);
  if (DVar1 == 0) {
    DVar1 = GetLastError();
    FUN_1000e855(DVar1);
  }
  else {
    if (DVar1 == 2) {
      bVar4 = bVar4 | 0x40;
    }
    else if (DVar1 == 3) {
      bVar4 = bVar4 | 8;
    }
    uVar2 = FUN_1000e8da();
    if (uVar2 != 0xffffffff) {
      FUN_1000e9fd(uVar2,param_1);
      *(byte *)((&DAT_100e0520)[(int)uVar2 >> 5] + 4 + (uVar2 & 0x1f) * 0x24) = bVar4 | 1;
      FUN_1000ec40(uVar2);
      return uVar2;
    }
    pDVar3 = FUN_1000e8c8();
    *pDVar3 = 0x18;
    pDVar3 = FUN_1000e8d1();
    *pDVar3 = 0;
  }
  return 0xffffffff;
}

