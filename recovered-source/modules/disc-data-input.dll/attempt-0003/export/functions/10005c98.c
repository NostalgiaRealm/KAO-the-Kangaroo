/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005c98 FUN_10005c98
 * Signature and identifiers may be inferred. Body: 10005c98-10005d2a
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10005c98(uint param_1)

{
  HANDLE hFile;
  BOOL BVar1;
  DWORD DVar2;
  DWORD *pDVar3;
  int iVar4;
  undefined4 uVar5;
  
  if (DAT_1000ac20 <= param_1) {
LAB_10005d19:
    pDVar3 = FUN_1000617e();
    *pDVar3 = 9;
    return 0xffffffff;
  }
  iVar4 = (param_1 & 0x1f) * 0x24;
  if ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + iVar4) & 1) == 0) goto LAB_10005d19;
  FUN_10006ffa(param_1);
  if ((*(byte *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + iVar4) & 1) != 0) {
    hFile = (HANDLE)FUN_10006fb8(param_1);
    BVar1 = FlushFileBuffers(hFile);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
    }
    else {
      DVar2 = 0;
    }
    uVar5 = 0;
    if (DVar2 == 0) goto LAB_10005d0e;
    pDVar3 = FUN_10006187();
    *pDVar3 = DVar2;
  }
  pDVar3 = FUN_1000617e();
  *pDVar3 = 9;
  uVar5 = 0xffffffff;
LAB_10005d0e:
  FUN_10007059(param_1);
  return uVar5;
}

