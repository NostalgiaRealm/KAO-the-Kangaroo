/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001090a FUN_1001090a
 * Signature and identifiers may be inferred. Body: 1001090a-1001099c
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1001090a(uint param_1)

{
  HANDLE hFile;
  BOOL BVar1;
  DWORD DVar2;
  DWORD *pDVar3;
  int iVar4;
  undefined4 uVar5;
  
  if (DAT_100e063c <= param_1) {
LAB_1001098b:
    pDVar3 = FUN_1000e938();
    *pDVar3 = 9;
    return 0xffffffff;
  }
  iVar4 = (param_1 & 0x1f) * 0x24;
  if ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + iVar4) & 1) == 0) goto LAB_1001098b;
  FUN_1000ec51(param_1);
  if ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + iVar4) & 1) != 0) {
    hFile = (HANDLE)FUN_1000eb68(param_1);
    BVar1 = FlushFileBuffers(hFile);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
    }
    else {
      DVar2 = 0;
    }
    uVar5 = 0;
    if (DVar2 == 0) goto LAB_10010980;
    pDVar3 = FUN_1000e941();
    *pDVar3 = DVar2;
  }
  pDVar3 = FUN_1000e938();
  *pDVar3 = 9;
  uVar5 = 0xffffffff;
LAB_10010980:
  FUN_1000ecb0(param_1);
  return uVar5;
}

