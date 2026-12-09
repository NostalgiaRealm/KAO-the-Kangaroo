/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ebaa FUN_1000ebaa
 * Signature and identifiers may be inferred. Body: 1000ebaa-1000ec50
 * Decompiler message: 
 */

uint __cdecl FUN_1000ebaa(HANDLE param_1,uint param_2)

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
    FUN_1000e8c5(DVar1);
  }
  else {
    if (DVar1 == 2) {
      bVar4 = bVar4 | 0x40;
    }
    else if (DVar1 == 3) {
      bVar4 = bVar4 | 8;
    }
    uVar2 = FUN_1000e94a();
    if (uVar2 != 0xffffffff) {
      FUN_1000ea6d(uVar2,param_1);
      *(byte *)((&DAT_100e0500)[(int)uVar2 >> 5] + 4 + (uVar2 & 0x1f) * 0x24) = bVar4 | 1;
      FUN_1000ecb0(uVar2);
      return uVar2;
    }
    pDVar3 = FUN_1000e938();
    *pDVar3 = 0x18;
    pDVar3 = FUN_1000e941();
    *pDVar3 = 0;
  }
  return 0xffffffff;
}

