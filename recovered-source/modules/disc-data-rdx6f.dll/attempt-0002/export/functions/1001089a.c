/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1001089a FUN_1001089a
 * Signature and identifiers may be inferred. Body: 1001089a-1001092c
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1001089a(uint param_1)

{
  HANDLE hFile;
  BOOL BVar1;
  DWORD DVar2;
  DWORD *pDVar3;
  int iVar4;
  undefined4 uVar5;
  
  if (DAT_100e065c <= param_1) {
LAB_1001091b:
    pDVar3 = FUN_1000e8c8();
    *pDVar3 = 9;
    return 0xffffffff;
  }
  iVar4 = (param_1 & 0x1f) * 0x24;
  if ((*(byte *)((&DAT_100e0520)[(int)param_1 >> 5] + 4 + iVar4) & 1) == 0) goto LAB_1001091b;
  FUN_1000ebe1(param_1);
  if ((*(byte *)((&DAT_100e0520)[(int)param_1 >> 5] + 4 + iVar4) & 1) != 0) {
    hFile = (HANDLE)FUN_1000eaf8(param_1);
    BVar1 = FlushFileBuffers(hFile);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
    }
    else {
      DVar2 = 0;
    }
    uVar5 = 0;
    if (DVar2 == 0) goto LAB_10010910;
    pDVar3 = FUN_1000e8d1();
    *pDVar3 = DVar2;
  }
  pDVar3 = FUN_1000e8c8();
  *pDVar3 = 9;
  uVar5 = 0xffffffff;
LAB_10010910:
  FUN_1000ec40(param_1);
  return uVar5;
}

