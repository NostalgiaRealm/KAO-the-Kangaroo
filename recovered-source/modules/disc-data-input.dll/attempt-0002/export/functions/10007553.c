/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10007553 FUN_10007553
 * Signature and identifiers may be inferred. Body: 10007553-100075d5
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10007553(uint param_1)

{
  int iVar1;
  int iVar2;
  HANDLE hObject;
  BOOL BVar3;
  DWORD DVar4;
  undefined4 uVar5;
  
  iVar1 = FUN_10006fb8(param_1);
  if (iVar1 != -1) {
    if ((param_1 == 1) || (param_1 == 2)) {
      iVar1 = FUN_10006fb8(2);
      iVar2 = FUN_10006fb8(1);
      if (iVar2 == iVar1) goto LAB_100075a1;
    }
    hObject = (HANDLE)FUN_10006fb8(param_1);
    BVar3 = CloseHandle(hObject);
    if (BVar3 == 0) {
      DVar4 = GetLastError();
      goto LAB_100075a3;
    }
  }
LAB_100075a1:
  DVar4 = 0;
LAB_100075a3:
  FUN_10006f39(param_1);
  *(undefined1 *)((&DAT_1000ab20)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) = 0;
  if (DVar4 == 0) {
    uVar5 = 0;
  }
  else {
    FUN_1000610b(DVar4);
    uVar5 = 0xffffffff;
  }
  return uVar5;
}

